program testmacros;

{

  Test macro functions, constants and record sizes of the SDL2 unit.
  The expected values are taken from the original C headers.

  No SDL2 function is called, hence the test works with and without
  SDL_RUNTIME_LOADING.

  This file is part of

    SDL2-for-Pascal
    Copyright (C) 2020-2026 PGD Community
    Visit: https://github.com/PascalGameDevelopment/SDL2-for-Pascal

}

{$I testsettings.inc}

uses
  SysUtils, SDL2;

var
  Failed: Integer = 0;

procedure Check(const Name: string; Found, Expected: Int64); overload;
begin
  if Found <> Expected then begin
    Inc(Failed);
    writeln('FAILED: ', Name, ': ', Expected, ' expected, found: ', Found);
  end;
end;

procedure Check(const Name: string; Found, Expected: Boolean); overload;
begin
  Check(Name, Ord(Found), Ord(Expected));
end;

begin
  writeln('Start SDL2 macro test... ');

  { sdl_audio.h }
  Check('SDL_AUDIO_ISFLOAT(AUDIO_F32)', SDL_AUDIO_ISFLOAT(AUDIO_F32) <> 0, True);
  Check('SDL_AUDIO_ISINT(AUDIO_F32)', SDL_AUDIO_ISINT(AUDIO_F32) <> 0, False);
  Check('SDL_AUDIO_ISINT(AUDIO_S16LSB)', SDL_AUDIO_ISINT(AUDIO_S16LSB) <> 0, True);
  Check('SDL_AUDIO_ISUNSIGNED(AUDIO_S16LSB)', SDL_AUDIO_ISUNSIGNED(AUDIO_S16LSB) <> 0, False);
  Check('SDL_AUDIO_ISUNSIGNED(AUDIO_U8)', SDL_AUDIO_ISUNSIGNED(AUDIO_U8) <> 0, True);
  Check('SDL_AUDIO_ISLITTLEENDIAN(AUDIO_S16MSB)', SDL_AUDIO_ISLITTLEENDIAN(AUDIO_S16MSB) <> 0, False);
  Check('SDL_AUDIO_ISLITTLEENDIAN(AUDIO_S16LSB)', SDL_AUDIO_ISLITTLEENDIAN(AUDIO_S16LSB) <> 0, True);
  Check('SDL_AUDIO_ALLOW_ANY_CHANGE', SDL_AUDIO_ALLOW_ANY_CHANGE, $0F);

  { sdl_timer.h, SDL_GetTicks() starts again at 0 after ~49 days }
  Check('SDL_TICKS_PASSED(100, 100)', SDL_TICKS_PASSED(100, 100), True);
  Check('SDL_TICKS_PASSED(101, 100)', SDL_TICKS_PASSED(101, 100), True);
  Check('SDL_TICKS_PASSED(99, 100)', SDL_TICKS_PASSED(99, 100), False);
  Check('SDL_TICKS_PASSED($80000000, $7FFFFFFF)', SDL_TICKS_PASSED($80000000, $7FFFFFFF), True);
  Check('SDL_TICKS_PASSED($7FFFFFFF, $80000000)', SDL_TICKS_PASSED($7FFFFFFF, $80000000), False);
  Check('SDL_TICKS_PASSED(5, $FFFFFFFF)', SDL_TICKS_PASSED(5, $FFFFFFFF), True);
  Check('SDL_TICKS_PASSED($FFFFFFFF, 5)', SDL_TICKS_PASSED($FFFFFFFF, 5), False);

  { sdl_video.h }
  Check('SDL_WINDOWPOS_ISCENTERED(CENTERED)', SDL_WINDOWPOS_ISCENTERED(SDL_WINDOWPOS_CENTERED), True);
  Check('SDL_WINDOWPOS_ISCENTERED(CENTERED_DISPLAY(1))', SDL_WINDOWPOS_ISCENTERED(SDL_WINDOWPOS_CENTERED_DISPLAY(1)), True);
  Check('SDL_WINDOWPOS_ISCENTERED(UNDEFINED)', SDL_WINDOWPOS_ISCENTERED(SDL_WINDOWPOS_UNDEFINED), False);
  Check('SDL_WINDOWPOS_ISUNDEFINED(UNDEFINED_DISPLAY(2))', SDL_WINDOWPOS_ISUNDEFINED(SDL_WINDOWPOS_UNDEFINED_DISPLAY(2)), True);
  Check('SDL_WINDOWPOS_ISUNDEFINED(-5)', SDL_WINDOWPOS_ISUNDEFINED(-5), False);
  Check('SDL_WINDOWPOS_CENTERED_DISPLAY(1)', SDL_WINDOWPOS_CENTERED_DISPLAY(1), $2FFF0001);

  { sdl_pixels.h }
  Check('SDL_PIXELFORMAT_INDEX8', SDL_PIXELFORMAT_INDEX8, 318769153);
  Check('SDL_PIXELFORMAT_BGR565', SDL_PIXELFORMAT_BGR565, 357896194);
  Check('SDL_PIXELFORMAT_BGRA8888', SDL_PIXELFORMAT_BGRA8888, 377888772);
  Check('SDL_ISPIXELFORMAT_FOURCC(YV12)', SDL_ISPIXELFORMAT_FOURCC(SDL_PIXELFORMAT_YV12), True);
  Check('SDL_ISPIXELFORMAT_FOURCC(RGB565)', SDL_ISPIXELFORMAT_FOURCC(SDL_PIXELFORMAT_RGB565), False);
  Check('SDL_ISPIXELFORMAT_FOURCC(UNKNOWN)', SDL_ISPIXELFORMAT_FOURCC(SDL_PIXELFORMAT_UNKNOWN), False);

  { sdl_events.h }
  Check('SDL_CONTROLLERTOUCHPADDOWN', SDL_CONTROLLERTOUCHPADDOWN, $656);
  Check('SDL_CONTROLLERTOUCHPADMOTION', SDL_CONTROLLERTOUCHPADMOTION, $657);
  Check('SDL_CONTROLLERTOUCHPADUP', SDL_CONTROLLERTOUCHPADUP, $658);
  Check('SDL_CONTROLLERSENSORUPDATE', SDL_CONTROLLERSENSORUPDATE, $659);
  Check('SizeOf(TSDL_Event)', SizeOf(TSDL_Event), 56);

  { sdl_hidapi.h, sdl_rwops.h }
  {$IFDEF CPU64}
  Check('SizeOf(TSDL_hid_device_info)', SizeOf(TSDL_hid_device_info), 80);
  {$IFNDEF WINDOWS}
  Check('SizeOf(TSDL_RWops)', SizeOf(TSDL_RWops), 72);
  {$ENDIF}
  {$ENDIF}

  if Failed > 0 then begin
    writeln(Failed, ' check(s) failed.');
    Halt(1);
  end;
  writeln('finished.');
end.
