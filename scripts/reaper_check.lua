-- Run by win_check.sh inside a REAPER with temporary settings.
local dir = "@DIR@/"
local log = io.open(dir .. "reaper.txt", "w")
local function say(...) log:write(string.format(...), "\n") log:flush() end

local begin = reaper.time_precise()

local digits = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"

local function decode(text)
  local out, bits, count = {}, 0, 0
  for c in text:gmatch("[%w%+/]") do
    bits, count = (bits << 6) | (digits:find(c, 1, true) - 1), count + 6
    if count >= 8 then
      count = count - 8
      out[#out + 1] = string.char((bits >> count) & 255)
      bits = bits & ((1 << count) - 1)
    end
  end
  return table.concat(out)
end

local function encode(data)
  local out = {}
  for i = 1, #data, 3 do
    local a, b, c = data:byte(i, i + 2)
    local bits = (a << 16) | ((b or 0) << 8) | (c or 0)
    for k = 0, 3 do
      local digit = (bits >> (18 - 6 * k)) & 63
      out[#out + 1] = (k == 2 and not b or k == 3 and not c) and "=" or digits:sub(digit + 1, digit + 1)
    end
  end
  return table.concat(out)
end

-- Replaces text in the state. Two lengths stand before it: that of the whole state, 8 bytes before JUCE's mark, and that
-- of the text, right after the mark.
local function replace(state, before, after)
  local mark, place = state:find("VC2!", 1, true), state:find(before, 1, true)
  if not mark or mark < 9 or not place then return state, false end
  local more = #after - #before
  state = state:sub(1, place - 1) .. after .. state:sub(place + #before)
  for _, at in ipairs({ mark - 8, mark + 4 }) do
    state = state:sub(1, at - 1) .. string.pack("<I4", string.unpack("<I4", state, at) + more) .. state:sub(at + 4)
  end
  return state, true
end

local function render(name)
  -- 32-bit float WAV, whole project, master mix.
  reaper.GetSetProjectInfo_String(0, "RENDER_FORMAT", "ZXZhdyAAAA==", true)
  reaper.GetSetProjectInfo_String(0, "RENDER_FILE", dir:sub(1, -2), true)
  reaper.GetSetProjectInfo_String(0, "RENDER_PATTERN", name, true)
  reaper.GetSetProjectInfo(0, "RENDER_SETTINGS", 0, true)
  reaper.GetSetProjectInfo(0, "RENDER_BOUNDSFLAG", 1, true)
  reaper.GetSetProjectInfo(0, "RENDER_SRATE", 48000, true)
  reaper.GetSetProjectInfo(0, "RENDER_CHANNELS", 2, true)
  reaper.GetSetProjectInfo(0, "RENDER_ADDTOPROJ", 0, true)
  reaper.Main_OnCommand(42230, 0)  -- render with the settings above, close the dialog when done
  local out = io.open(dir .. name .. ".wav", "rb")
  if not out then return false end
  out:close()
  say("rendered %s after %.1f s", name, reaper.time_precise() - begin)
  return true
end

local function setByName(track, fx, wanted, value)
  for i = 0, reaper.TrackFX_GetNumParams(track, fx) - 1 do
    local _, label = reaper.TrackFX_GetParamName(track, fx, i)
    if label == wanted then return reaper.TrackFX_SetParamNormalized(track, fx, i, value) end
  end
  return false
end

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
    say("  %-20s %s", label, value)
  end

  if not render("new") then return say("FAIL nothing was rendered") end

  -- Put pedals on the board, inside the saved state. A new project has only the amp.
  local _, chunk = reaper.TrackFX_GetNamedConfigParm(track, fx, "vst_chunk")
  local after = 'board="feitio,neblina,saudade,espiral,turbina,amps,enxame,dezena,pelo,bruto,ferrugem,fado,quimera,crista,abismo,aperto"'
  local state, swapped = replace(decode(chunk), 'board="amps"', after)
  if not swapped then return say("FAIL no board in the saved state") end
  reaper.TrackFX_SetNamedConfigParm(track, fx, "vst_chunk", encode(state))
  if not (setByName(track, fx, "Pelo On", 1) and setByName(track, fx, "Pelo Sustain", 0.8)
          and setByName(track, fx, "Fado On", 1) and setByName(track, fx, "Crista On", 1)
          and setByName(track, fx, "Crista Clipping", 0.5) and setByName(track, fx, "Saudade On", 1)
          and setByName(track, fx, "Neblina On", 1) and setByName(track, fx, "Neblina Mod", 0)) then return say("FAIL parameters not found") end

  reaper.Main_SaveProjectEx(0, dir .. "check.rpp", 0)
  reaper.Main_openProject("noprompt:" .. dir .. "check.rpp")
  track = reaper.GetTrack(0, 0)
  _, chunk = reaper.TrackFX_GetNamedConfigParm(track, fx, "vst_chunk")
  if not decode(chunk):find(after, 1, true) then return say("FAIL the board was not restored") end
  say("project saved and opened again with the same board")
  if not render("reopened") then return say("FAIL nothing was rendered") end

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
