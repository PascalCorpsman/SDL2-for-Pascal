// from SDL_atomic.h

{**
 * Atomic locks are efficient spinlocks using CPU instructions,
 * but are vulnerable to starvation and can spin forever if a thread
 * holding a lock has been terminated.  For this reason you should
 * minimize the code executed inside an atomic lock and never do
 * expensive things like API or system calls while holding them.
 *
 * The atomic locks are not safe to lock recursively.
 *}
type
	PPSDL_SpinLock = ^PSDL_SpinLock;
	PSDL_SpinLock = ^TSDL_SpinLock;
	TSDL_SpinLock = type cint;

type
  TSDL_AtomicTryLock_func = function(lock: PSDL_SpinLock): TSDL_bool; cdecl;
var
{**
 * Try to lock a spin lock by setting it to a non-zero value.
 *}
  SDL_AtomicTryLock : TSDL_AtomicTryLock_func = Nil;

type
  TSDL_AtomicLock_proc = procedure(lock: PSDL_SpinLock); cdecl;
var
{**
 * Lock a spin lock by setting it to a non-zero value.
 *}
  SDL_AtomicLock : TSDL_AtomicLock_proc = Nil;

type
  TSDL_AtomicUnlock_proc = procedure(lock: PSDL_SpinLock); cdecl;
var
{**
 * Unlock a spin lock by setting it to 0.
 *
 * Always returns immediately.
 *}
  SDL_AtomicUnlock : TSDL_AtomicUnlock_proc = Nil;

{**
 * The compiler barrier prevents the compiler from reordering
 * reads and writes to globally visible variables across the call.
 *}
procedure SDL_CompilerBarrier();

type
	{**
	 * A type representing an atomic integer value.  It is a record
	 * so people don't accidentally use numeric operations on it.
	 *}
	PPSDL_Atomic = ^PSDL_Atomic;
	PSDL_Atomic = ^TSDL_Atomic;
	TSDL_Atomic = record
		Value: cint
	end;

type
  TSDL_AtomicCAS_func = function(atomic: PSDL_Atomic; oldValue, newValue: cint): TSDL_bool; cdecl;
var
{**
 * Set an atomic variable to a new value if it is currently an old value.
 *}
  SDL_AtomicCAS : TSDL_AtomicCAS_func = Nil;

type
  TSDL_AtomicSet_func = function(atomic: PSDL_Atomic; value: cint): cint; cdecl;
var
{**
 * Set an atomic variable to a new value and return the old one.
 *
 * This function also acts as a full memory barrier.
 *}
  SDL_AtomicSet : TSDL_AtomicSet_func = Nil;

type
  TSDL_AtomicGet_func = function(atomic: PSDL_Atomic): cint; cdecl;
var
{**
 * Get the value of an atomic variable.
 *}
  SDL_AtomicGet : TSDL_AtomicGet_func = Nil;

type
  TSDL_AtomicAdd_func = function(atomic: PSDL_Atomic; value: cint): cint; cdecl;
var
{**
 * Add to an atomic variable, and return the old value.
 *
 * This function also acts as a full memory barrier.
 *}
  SDL_AtomicAdd : TSDL_AtomicAdd_func = Nil;

{**
 * Increment an atomic variable used as a reference count.
 *}
function SDL_AtomicIncRef(atomic: PSDL_Atomic): cint;
{**
 * Decrement an atomic variable used as a reference count
 * and check if it reached zero after decrementing.
 *}
function SDL_AtomicDecRef(atomic: PSDL_Atomic): Boolean;

type
  TSDL_AtomicCASPtr_func = function(ptr: PPointer; oldValue, newValue: Pointer): TSDL_bool; cdecl;
var
{**
 * Set a pointer to a new value if it is currently an old value.
 *}
  SDL_AtomicCASPtr : TSDL_AtomicCASPtr_func = Nil;

type
  TSDL_AtomicSetPtr_func = function(ptr: PPointer; value: Pointer): Pointer; cdecl;
var
{**
 * Set a pointer to a new value atomically, and return the old value.
 *}
  SDL_AtomicSetPtr : TSDL_AtomicSetPtr_func = Nil;

type
  TSDL_AtomicGetPtr_func = function(ptr: PPointer): Pointer; cdecl;
var
{**
 * Get the value of a pointer atomically.
 *}
  SDL_AtomicGetPtr : TSDL_AtomicGetPtr_func = Nil;

