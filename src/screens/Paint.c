#include "screens/Paint.h"
#include "draw/Draw.h"
#include "draw/Text.h"
#include "screens/Style.h"

void PaintPanel(SDL_FRect rect, float cut, SDL_Color fill, SDL_Color border, float thickness, float glow)
{
	DrawPlate(rect, cut, border, glow);
	DrawPlate(Inflate(rect, -thickness), cut - 0.6f * thickness, fill, 0);
}

// How strongly a widget is highlighted: under the mouse or the keyboard cursor, and more while pressed.
float PaintLift(const App* app, Widget widget)
{
	return app->heat[widget] + (app->pressed == widget && app->focus == widget ? 0.7f : 0.0f);
}

SDL_Color PaintOutline(const App* app, Widget widget, SDL_Color normal)
{
	return app->keyboard && app->focus == widget ? WHITE : normal;
}

// `strength` fades the mark into `ground`. A lit mark is a neon tube: it glows and has a bright core.
void PaintMark(Player mark, SDL_FRect box, float weight, float progress, SDL_Color ground, float strength, bool lit)
{
	const float cx = box.x + box.w / 2, cy = box.y + box.h / 2, reach = 0.26f * box.w;
	if (progress <= 0) return;
	for (int core = 0; core <= (int)lit; core++)
	{
		const SDL_Color color = DrawMix(ground, core ? DrawMix(MARK[mark], WHITE, 0.8f) : MARK[mark], strength);
		const float radius = (core ? CORE : 1) * weight * box.w / 2, glow = lit && !core ? MARK_GLOW * box.w : 0;
		if (mark == PLAYER_O) DrawArc(cx, cy, 0.27f * box.w, 2 * radius, progress, color, glow);
		for (int side = -1; side <= 1 && mark == PLAYER_X; side += 2)
		{
			const float part = SDL_clamp(2 * progress - (side > 0 ? 1.0f : 0.0f), 0.0f, 1.0f) * 2 * reach;
			const float x = cx + (float)side * reach, y = cy - reach;
			if (part > 0) DrawCapsule(x, y, x - (float)side * part, y + part, radius, color, glow);
		}
	}
}

float PaintKeycapWidth(const Layout* layout, const char* key)
{
	return TextWidth(key, 12 * layout->unit) + 14 * layout->unit;
}

void PaintKeycap(const Layout* layout, const char* key, float x, float y, SDL_Color fill, bool on_amber)
{
	const float u = layout->unit, width = PaintKeycapWidth(layout, key);
	PaintPanel((SDL_FRect){x, y - 11 * u, width, 22 * u}, 0, fill, on_amber ? AMBER_EDGE : KEYCAP, SDL_max(u, 1.0f), 0);
	TextDraw(key, 12 * u, x + width / 2, y, 0.5f, on_amber ? AMBER_INK : MUTED);
}

void PaintButton(const App* app, const Layout* layout, Widget widget, const char* label, const char* key, bool primary)
{
	const float u = layout->unit;
	const SDL_FRect rect = layout->widget[widget];
	const SDL_Color fill = DrawMix(primary ? AMBER : SURFACE, primary ? WHITE : GRID, 0.35f * PaintLift(app, widget));
	const float label_width = TextWidth(label, 16 * u);
	const float x = rect.x + (rect.w - label_width - 10 * u - PaintKeycapWidth(layout, key)) / 2,
				y = rect.y + rect.h / 2;
	PaintPanel(rect, 10 * u, fill, PaintOutline(app, widget, primary ? fill : EDGE), 2 * u, primary ? 10 * u : 0);
	TextDraw(label, 16 * u, x, y, 0, primary ? GROUND : TEXT);
	PaintKeycap(layout, key, x + label_width + 10 * u, y, fill, primary);
}
