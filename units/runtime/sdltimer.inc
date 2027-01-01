// based on "sdl_timer.h" (2.0.14)

type
  TSDL_GetTicks_func = function(): cuint32; cdecl;
var
{**
 *  Get the number of milliseconds since the SDL library initialization.
 *
 *  This value wraps if the program runs for more than ~49 days.
 *}
  SDL_GetTicks : TSDL_GetTicks_func = Nil;

type
  TSDL_GetTicks64_func = function(): cuint64; cdecl;
var
{**
 * Get the number of milliseconds since SDL library initialization.
 *
 * Note that you should not use the SDL_TICKS_PASSED macro with values
 * returned by this function, as that macro does clever math to compensate for
 * the 32-bit overflow every ~49 days that SDL_GetTicks() suffers from. 64-bit
 * values from this function can be safely compared directly.
 *}
  SDL_GetTicks64 : TSDL_GetTicks64_func = Nil;

{**
 * \brief Compare SDL ticks values, and return true if A has passed B
 *
 * e.g. if you want to wait 100 ms, you could do this:
 *  Uint32 timeout = SDL_GetTicks() + 100;
 *  while (!SDL_TICKS_PASSED(SDL_GetTicks(), timeout)) [
 *      ... do work until timeout has elapsed
 *  ]
 *}
// #define SDL_TICKS_PASSED(A, B)  ((Sint32)((B) - (A)) <= 0)
function SDL_TICKS_PASSED(const A, B: cuint32): Boolean;

type
  TSDL_GetPerformanceCounter_func = function(): cuint64; cdecl;
var
{**
 *  Get the current value of the high resolution counter
 *}
  SDL_GetPerformanceCounter : TSDL_GetPerformanceCounter_func = Nil;

type
  TSDL_GetPerformanceFrequency_func = function(): cuint64; cdecl;
var
{**
 *  Get the count per second of the high resolution counter
 *}
  SDL_GetPerformanceFrequency : TSDL_GetPerformanceFrequency_func = Nil;

type
  TSDL_Delay_proc = procedure(ms: cuint32); cdecl;
var
{**
 *  Wait a specified number of milliseconds before returning.
 *}
  SDL_Delay : TSDL_Delay_proc = Nil;


type
  {**
   *  Function prototype for the timer callback function.
   *
   *  The callback function is passed the current timer interval and returns
   *  the next timer interval.  If the returned value is the same as the one
   *  passed in, the periodic alarm continues, otherwise a new alarm is
   *  scheduled.  If the callback returns 0, the periodic alarm is cancelled.
   *}
  PPSDL_TimerCallback = ^PSDL_TimerCallback;
  PSDL_TimerCallback = ^TSDL_TimerCallback;
  TSDL_TimerCallback = function(interval: cuint32; param: Pointer): cuint32; cdecl;

  {**
   * Definition of the timer ID type.
   *}
  PPSDL_TimerID = ^PSDL_TimerID;
  PSDL_TimerID = ^TSDL_TimerID;
  TSDL_TimerID = cint;

type
  TSDL_AddTimer_func = function(interval: cuint32; callback: TSDL_TimerCallback; param: Pointer): TSDL_TimerID; cdecl;
var
{**
 *  Add a new timer to the pool of timers already running.
 *
 *  A timer ID, or NULL when an error occurs.
 *}
  SDL_AddTimer : TSDL_AddTimer_func = Nil;


type
  TSDL_RemoveTimer_func = function(id: TSDL_TimerID): Boolean; cdecl;
var
{**
 *  Remove a timer knowing its ID.
 *
 *  A boolean value indicating success or failure.
 *
 *  It is not safe to remove a timer multiple times.
 *}
  SDL_RemoveTimer : TSDL_RemoveTimer_func = Nil;

