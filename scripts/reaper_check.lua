-- Run by win_check.sh inside a REAPER with temporary settings.
local dir = "@DIR@/"
local log = io.open(dir .. "reaper.txt", "w")
local function say(...) log:write(string.format(...), "\n") log:flush() end

local begin = reaper.time_precise()

local function main()
  say("script started")
  reaper.GetSetProjectInfo(0, "PROJECT_SRATE", 48000, true)
  reaper.GetSetProjectInfo(0, "PROJECT_SRATE_USE", 1, true)
  reaper.InsertTrackAtIndex(0, false)
  local track = reaper.GetTrack(0, 0)
  reaper.SetOnlyTrackSelected(track)
  reaper.SetEditCurPos(0, false, false)
  reaper.InsertMedia(dir .. "in.wav", 0)

  local fx = reaper.TrackFX_AddByName(track, "VST3:@PLUGIN@", false, -1)
  if fx < 0 then return say("FAIL plugin not found by REAPER") end
  local _, name = reaper.TrackFX_GetFXName(track, fx)
  say("loaded after %.1f s: %s, %d parameters", reaper.time_precise() - begin, name, reaper.TrackFX_GetNumParams(track, fx))
  for i = 0, reaper.TrackFX_GetNumParams(track, fx) - 1 do
    local _, label = reaper.TrackFX_GetParamName(track, fx, i)
    local _, value = reaper.TrackFX_GetFormattedParamValue(track, fx, i)
    say("  %-9s %s", label, value)
  end

  -- 32-bit float WAV, whole project, master mix.
  reaper.GetSetProjectInfo_String(0, "RENDER_FORMAT", "ZXZhdyAAAA==", true)
  reaper.GetSetProjectInfo_String(0, "RENDER_FILE", dir:sub(1, -2), true)
  reaper.GetSetProjectInfo_String(0, "RENDER_PATTERN", "out", true)
  reaper.GetSetProjectInfo(0, "RENDER_SETTINGS", 0, true)
  reaper.GetSetProjectInfo(0, "RENDER_BOUNDSFLAG", 1, true)
  reaper.GetSetProjectInfo(0, "RENDER_SRATE", 48000, true)
  reaper.GetSetProjectInfo(0, "RENDER_CHANNELS", 2, true)
  reaper.GetSetProjectInfo(0, "RENDER_ADDTOPROJ", 0, true)
  reaper.Main_OnCommand(42230, 0)  -- render with the settings above, close the dialog when done
  local out = io.open(dir .. "out.wav", "rb")
  if not out then return say("FAIL nothing was rendered") end
  out:close()
  say("rendered after %.1f s", reaper.time_precise() - begin)

  reaper.TrackFX_Show(track, fx, 3)  -- open the plugin window, for win_capture.ps1
  return true
end

local function quit()
  log:close()
  reaper.Main_SaveProjectEx(0, dir .. "check.rpp", 0)
  reaper.Main_OnCommand(40004, 0)
end

local ok, result = pcall(main)
if not ok then say("FAIL %s", result) end
if not (ok and result) then return quit() end

local started = reaper.time_precise()
local function waitForCapture()
  local picture = io.open(dir .. "window.txt", "rb")
  if picture then
    picture:close()
    say("done")
    quit()
  elseif reaper.time_precise() - started > 30 then
    say("FAIL plugin window was not captured")
    quit()
  else
    reaper.defer(waitForCapture)
  end
end
waitForCapture()
