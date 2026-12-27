#include "draw/Draw.h"
#include "draw/Window.h"

#define PI 3.14159265f
#define CAP_STEPS 12 // straight pieces in the round end of a capsule
#define MAX_POINTS (2 * (CAP_STEPS + 1))
#define MAX_ARC_STEPS 64
#define PIXELS_PER_STEP 2.5f // length of the straight pieces a ring is cut into
#define HALO 0.35f           // how strong a glow is where it meets its shape

SDL_Color DrawMix(SDL_Color from, SDL_Color to, float amount)
{
	const float t = SDL_clamp(amount, 0.0f, 1.0f);
	return (SDL_Color){
		(Uint8)((float)from.r + (float)(to.r - from.r) * t + 0.5f),
		(Uint8)((float)from.g + (float)(to.g - from.g) * t + 0.5f),
		(Uint8)((float)from.b + (float)(to.b - from.b) * t + 0.5f),
		255,
	};
}

void DrawRect(SDL_FRect rect, SDL_Color color)
{
	SDL_SetRenderDrawColor(WindowRenderer(), color.r, color.g, color.b, color.a);
	SDL_RenderFillRect(WindowRenderer(), &rect);
}

static SDL_FColor Tint(SDL_Color color, float alpha)
{
	return (SDL_FColor){(float)color.r / 255, (float)color.g / 255, (float)color.b / 255, (float)color.a / 255 * alpha};
}

static bool Near(SDL_FPoint a, SDL_FPoint b)
{
	return SDL_fabsf(a.x - b.x) + SDL_fabsf(a.y - b.y) < 0.01f;
}

// Fills a convex outline given clockwise. The edge fades out over one pixel; the halo is drawn first, under the shape.
static void FillConvex(SDL_FPoint* points, int given, SDL_Color color, float glow)
{
	SDL_Vertex vertices[2 * MAX_POINTS];
	int indices[9 * MAX_POINTS];
	SDL_FPoint normals[MAX_POINTS];
	int count = 0, used = 0;

	for (int i = 0; i < given; i++)
		if (count == 0 || !Near(points[count - 1], points[i])) points[count++] = points[i];
	if (count > 1 && Near(points[0], points[count - 1])) count--;
	if (count < 3) return;
	for (int i = 0, last = count - 1; i < count; last = i++)
	{
		const float dx = points[i].x - points[last].x, dy = points[i].y - points[last].y;
		const float length = SDL_sqrtf(dx * dx + dy * dy);
		const int corner[] = {2 * last, 2 * i, 2 * i + 1, 2 * i + 1, 2 * last + 1, 2 * last, 0, 2 * (i - 1), 2 * i};
		normals[last] = (SDL_FPoint){dy / length, -dx / length};
		SDL_memcpy(indices + used, corner, sizeof corner);
		used += i < 2 ? 6 : 9; // the last three fill the inside, as a fan around the first point
	}
	for (int halo = glow > 0; halo >= 0; halo--)
	{
		const SDL_FColor solid = Tint(color, halo ? HALO : 1);
		const SDL_FColor clear = Tint(color, 0);
		const float reach = halo ? glow : 0.5f;
		for (int i = 0, last = count - 1; i < count; last = i++)
		{
			float nx = (normals[last].x + normals[i].x) / 2, ny = (normals[last].y + normals[i].y) / 2;
			const float scale = 1 / SDL_max(nx * nx + ny * ny, 0.01f);
			nx *= scale;
			ny *= scale;
			vertices[2 * i] = (SDL_Vertex){{points[i].x - nx / 2, points[i].y - ny / 2}, solid, {0, 0}};
			vertices[2 * i + 1] = (SDL_Vertex){{points[i].x + nx * reach, points[i].y + ny * reach}, clear, {0, 0}};
		}
		SDL_RenderGeometry(WindowRenderer(), NULL, vertices, 2 * count, indices, used);
	}
}

void DrawCapsule(float ax, float ay, float bx, float by, float radius, SDL_Color color, float glow)
{
	SDL_FPoint points[MAX_POINTS];
	const float angle = SDL_atan2f(by - ay, bx - ax) - PI / 2;
	for (int i = 0; i <= CAP_STEPS; i++)
	{
		const float turn = angle + PI * (float)i / CAP_STEPS;
		const float x = radius * SDL_cosf(turn), y = radius * SDL_sinf(turn);
		points[i] = (SDL_FPoint){bx + x, by + y};
		points[CAP_STEPS + 1 + i] = (SDL_FPoint){ax - x, ay - y};
	}
	FillConvex(points, MAX_POINTS, color, glow);
}

void DrawPlate(SDL_FRect rect, float cut, SDL_Color color, float glow)
{
	const float c = SDL_clamp(cut, 0.0f, SDL_min(rect.w, rect.h) / 2);
	const float right = rect.x + rect.w, bottom = rect.y + rect.h;
	SDL_FPoint points[] = {{rect.x + c, rect.y}, {right, rect.y},  {right, bottom - c},
	                       {right - c, bottom},  {rect.x, bottom}, {rect.x, rect.y + c}};
	if (rect.w > 0 && rect.h > 0) FillConvex(points, 6, color, glow);
}

void DrawArc(float cx, float cy, float radius, float thickness, float sweep, SDL_Color color, float glow)
{
	SDL_Vertex vertices[4 * (MAX_ARC_STEPS + 1)];
	int indices[18 * MAX_ARC_STEPS];
	const float inner = radius - thickness / 2, outer = radius + thickness / 2;
	const float turn = SDL_min(sweep, 1.0f) * 2 * PI;
	const float end_x = cx + radius * SDL_sinf(turn), end_y = cy - radius * SDL_cosf(turn);
	const int steps = SDL_clamp((int)((outer + glow) * turn / PIXELS_PER_STEP), 4, MAX_ARC_STEPS);
	int used = 0;

	if (sweep <= 0) return;
	for (int i = 0; i < 4 * steps; i++)
	{
		const int band[] = {i, i + 4, i + 5, i + 5, i + 1, i};
		if (i % 4 == 3) continue;
		SDL_memcpy(indices + used, band, sizeof band);
		used += 6;
	}
	for (int halo = glow > 0; halo >= 0; halo--)
	{
		const SDL_FColor solid = Tint(color, halo ? HALO : 1), clear = Tint(color, 0);
		const float reach = halo ? glow : 0.5f;
		const float radii[4] = {SDL_max(inner - reach, 0.0f), inner + 0.5f, outer - 0.5f, outer + reach};
		for (int i = 0; i <= steps; i++)
		{
			const float angle = turn * (float)i / (float)steps - PI / 2;
			const float dx = SDL_cosf(angle), dy = SDL_sinf(angle);
			for (int k = 0; k < 4; k++)
				vertices[4 * i + k] =
					(SDL_Vertex){{cx + radii[k] * dx, cy + radii[k] * dy}, k == 0 || k == 3 ? clear : solid, {0, 0}};
		}
		SDL_RenderGeometry(WindowRenderer(), NULL, vertices, 4 * (steps + 1), indices, used);
	}
	if (sweep >= 1) return;
	DrawCapsule(cx, cy - radius, cx, cy - radius, thickness / 2, color, glow);
	DrawCapsule(end_x, end_y, end_x, end_y, thickness / 2, color, glow);
}
