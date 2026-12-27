param([Parameter(Mandatory)][string]$Path)
$ErrorActionPreference = 'Stop'

$game = Start-Process $Path -PassThru
$null = $game.Handle # without this, ExitCode stays empty
Start-Sleep 5
if ($game.HasExited) { throw "The game stopped on its own with exit code $($game.ExitCode)" }
$game.Refresh()
if (-not $game.CloseMainWindow()) { $game.Kill(); throw 'The game has no window to close' }
if (-not $game.WaitForExit(10000)) { $game.Kill(); throw 'The game did not close' }
if ($game.ExitCode -ne 0) { throw "The game failed with exit code $($game.ExitCode)" }
'The game opened and closed normally.'
