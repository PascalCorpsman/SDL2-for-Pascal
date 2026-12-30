program testruntimeloading;

{

  Test loading of the SDL2 library at runtime.

  The define SDL_RUNTIME_LOADING needs to be set for the whole project, e.g.:

    fpc -B -dSDL_RUNTIME_LOADING testruntimeloading.pas

  The file name of the library may be given as first parameter. The test uses the
  dummy drivers of SDL2, hence neither a screen nor a sound card is needed. Before
  SDL 2.0.22 the drivers can only be selected by environment variables:

    SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./testruntimeloading

  This file is part of

    SDL2-for-Pascal
    Copyright (C) 2020-2026 PGD Community
    Visit: https://github.com/PascalGameDevelopment/SDL2-for-Pascal

}

{$I testsettings.inc}

{$IFNDEF SDL_RUNTIME_LOADING}
  {$FATAL Please define SDL_RUNTIME_LOADING (-dSDL_RUNTIME_LOADING).}
{$ENDIF}

uses
  SysUtils, SDL2;

type
  ESDL2Error = class(Exception);

procedure Check(Condition: Boolean; const Msg: string);
begin
  if not Condition then
    raise ESDL2Error.Create(Msg);
end;

procedure CheckSDL(Condition: Boolean; const Msg: string);
begin
  if not Condition then
    raise ESDL2Error.Create(Msg + ' failed: ' + string(SDL_GetError()));
end;

procedure TestLibrary;
const
  Data: array[0..3] of Byte = (1, 2, 3, 4);
var
  Window: PSDL_Window;
  Renderer: PSDL_Renderer;
  Surface, Target: PSDL_Surface;
  RW: PSDL_RWops;
  Event: TSDL_Event;
  Rect: TSDL_Rect;
  Pixel: LongWord;
begin
  SDL_SetHint('SDL_VIDEODRIVER', 'dummy');
  SDL_SetHint('SDL_AUDIODRIVER', 'dummy');
  CheckSDL(SDL_Init(SDL_INIT_VIDEO or SDL_INIT_AUDIO) = 0, 'SDL_Init');

  { window and renderer }
  Window := SDL_CreateWindow('Test', SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 64, 64, SDL_WINDOW_HIDDEN);
  CheckSDL(Window <> nil, 'SDL_CreateWindow');
  Renderer := SDL_CreateRenderer(Window, -1, SDL_RENDERER_SOFTWARE);
  CheckSDL(Renderer <> nil, 'SDL_CreateRenderer');
  CheckSDL(SDL_SetRenderDrawColor(Renderer, 255, 0, 0, 255) = 0, 'SDL_SetRenderDrawColor');
  CheckSDL(SDL_RenderClear(Renderer) = 0, 'SDL_RenderClear');
  Rect.x := 1; Rect.y := 1; Rect.w := 1; Rect.h := 1;
  Pixel := 0;
  CheckSDL(SDL_RenderReadPixels(Renderer, @Rect, SDL_PIXELFORMAT_ARGB8888, @Pixel, 4) = 0, 'SDL_RenderReadPixels');
  Check(Pixel = $FFFF0000, 'SDL_RenderReadPixels: wrong color $' + IntToHex(Pixel, 8));
  SDL_RenderPresent(Renderer);
  SDL_DestroyRenderer(Renderer);
  SDL_DestroyWindow(Window);

  { SDL_BlitSurface and SDL_BlitSurfaceScaled have a different name in the library }
  Surface := SDL_CreateRGBSurfaceWithFormat(0, 8, 8, 32, SDL_PIXELFORMAT_ARGB8888);
  Target := SDL_CreateRGBSurfaceWithFormat(0, 8, 8, 32, SDL_PIXELFORMAT_ARGB8888);
  CheckSDL((Surface <> nil) and (Target <> nil), 'SDL_CreateRGBSurfaceWithFormat');
  CheckSDL(SDL_FillRect(Surface, nil, SDL_MapRGB(Surface^.format, 0, 255, 0)) = 0, 'SDL_FillRect');
  CheckSDL(SDL_BlitSurface(Surface, nil, Target, nil) = 0, 'SDL_BlitSurface');
  Check(PLongWord(Target^.pixels)^ = $FF00FF00, 'SDL_BlitSurface: wrong color');
  CheckSDL(SDL_BlitSurfaceScaled(Surface, nil, Target, nil) = 0, 'SDL_BlitSurfaceScaled');
  SDL_FreeSurface(Surface);
  SDL_FreeSurface(Target);

  { events }
  while SDL_PollEvent(@Event) <> 0 do ;
  FillChar(Event, SizeOf(Event), 0);
  Event.type_ := SDL_USEREVENT;
  CheckSDL(SDL_PushEvent(@Event) = 1, 'SDL_PushEvent');
  CheckSDL(SDL_PollEvent(@Event) = 1, 'SDL_PollEvent');
  Check(Event.type_ = SDL_USEREVENT, 'SDL_PollEvent: wrong event type');

  { file access }
  RW := SDL_RWFromConstMem(@Data, SizeOf(Data));
  CheckSDL(RW <> nil, 'SDL_RWFromConstMem');
  Check(SDL_ReadLE32(RW) = $04030201, 'SDL_ReadLE32: wrong value');
  SDL_RWclose(RW);

  { SDL_nlog has a different name in the library, too }
  Check(Abs(SDL_nlog(1)) < 0.0001, 'SDL_nlog: wrong value');
  Check(SDL_GetPerformanceFrequency() > 0, 'SDL_GetPerformanceFrequency: wrong value');

  SDL_Quit();
end;

var
  Version: TSDL_Version;
begin
  writeln('Start SDL2 runtime loading test... ');
  try
    Check(not SDL_LoadLib('this_library_does_not_exist'), 'SDL_LoadLib: False expected');
    Check(SDL_LoadLib(ParamStr(1)), 'SDL_LoadLib failed.');
    SDL_GetVersion(@Version);
    writeln('SDL ', Version.major, '.', Version.minor, '.', Version.patch, ' loaded.');
    TestLibrary;

    SDL_UnLoadLib();
    Check(not Assigned(SDL_Init), 'SDL_UnLoadLib: SDL_Init is still assigned.');

    { loading it again must work as well }
    Check(SDL_LoadLib(ParamStr(1)), 'Second call of SDL_LoadLib failed.');
    TestLibrary;
  except
    on E: Exception do begin
      writeln('FAILED: ', E.ClassName, ': ', E.Message);
      Halt(1);
    end;
  end;
  writeln('finished.');
end.
