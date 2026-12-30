//from "sdl_renderer.h"

  {**
   *  Flags used when creating a rendering context
   *}
const
  SDL_RENDERER_SOFTWARE = $00000001;          {**< The renderer is a software fallback *}
  SDL_RENDERER_ACCELERATED = $00000002;       {**< The renderer uses hardware
                                                   acceleration *}
  SDL_RENDERER_PRESENTVSYNC = $00000004;      {**< Present is synchronized
                                                   with the refresh rate *}
  SDL_RENDERER_TARGETTEXTURE = $00000008;     {**< The renderer supports
                                                   rendering to texture *}

type
  PPSDL_RendererFlags = ^PSDL_RendererFlags;
  PSDL_RendererFlags = ^TSDL_RendererFlags;
  TSDL_RendererFlags = Word;

  {**
   *  Information on the capabilities of a render driver or context.
   *}
  PPSDL_RendererInfo = ^PSDL_RendererInfo;
  PSDL_RendererInfo = ^TSDL_RendererInfo;
  TSDL_RendererInfo = record  
    name: PAnsiChar;                         {**< The name of the renderer *}
    flags: cuint32;                           {**< Supported ::SDL_RendererFlags *}
    num_texture_formats: cuint32;             {**< The number of available texture formats *}
    texture_formats: array[0..15] of cuint32; {**< The available texture formats *}
    max_texture_width: cint32;               {**< The maximimum texture width *}
    max_texture_height: cint32;              {**< The maximimum texture height *}
  end;

  PPSDL_Vertex = ^PSDL_Vertex;
  PSDL_Vertex = ^TSDL_Vertex;
  TSDL_Vertex = record
    position: TSDL_FPoint;
    color: TSDL_Color;
    tex_coord: TSDL_FPoint;
  end;

{**
 * The scaling mode for a texture.
 *}
  PPSDL_ScaleMode = ^PSDL_ScaleMode;
  PSDL_ScaleMode = ^TSDL_ScaleMode;
  TSDL_ScaleMode = type cint;

const
  SDL_ScaleModeNearest = TSDL_ScaleMode(0); {**< nearest pixel sampling *}
  SDL_ScaleModeLinear  = TSDL_ScaleMode(1); {**< linear filtering *}
  SDL_ScaleModeBest    = TSDL_ScaleMode(2); {**< anisotropic filtering *}

  {**
   *  The access pattern allowed for a texture.
   *}
type
  PPSDL_TextureAccess = ^PSDL_TextureAccess;
  PSDL_TextureAccess = ^TSDL_TextureAccess;
  TSDL_TextureAccess = type cint;

const
  SDL_TEXTUREACCESS_STATIC    = 0; {**< Changes rarely, not lockable *}
  SDL_TEXTUREACCESS_STREAMING = 1; {**< Changes frequently, lockable *}
  SDL_TEXTUREACCESS_TARGET    = 2; {**< Texture can be used as a render target *}

type
  {**
   *  The texture channel modulation used in SDL_RenderCopy().
   *}
  PPSDL_TextureModulate = ^PSDL_TextureModulate;
  PSDL_TextureModulate = ^TSDL_TextureModulate;
  TSDL_TextureModulate = type cint;

const
  SDL_TEXTUREMODULATE_NONE  = TSDL_TextureModulate(0); {**< No modulation *}
  SDL_TEXTUREMODULATE_COLOR = TSDL_TextureModulate(1); {**< srcC = srcC * color *}
  SDL_TEXTUREMODULATE_ALPHA = TSDL_TextureModulate(2); {**< srcA = srcA * alpha *}

type
  {**
   *  Flip constants for SDL_RenderCopyEx
   *}
  PPSDL_RenderFlip = ^PSDL_RenderFlip;
  PSDL_RenderFlip = ^TSDL_RenderFlip;
  TSDL_RenderFlip = type cint;

const
  SDL_FLIP_NONE       = TSDL_RenderFlip($0); {**< Do not flip *}
  SDL_FLIP_HORIZONTAL = TSDL_RenderFlip($1); {**< flip horizontally *}
  SDL_FLIP_VERTICAL   = TSDL_RenderFlip($2); {**< flip vertically *}

type
  {**
   *  A structure representing rendering state
   *}

  PPSDL_Renderer = ^PSDL_Renderer;
  PSDL_Renderer = type Pointer;

  {**
   *  An efficient driver-specific representation of pixel data
   *}
  PPSDL_Texture = ^PSDL_Texture;
  PSDL_Texture = type Pointer;

  {* Function prototypes *}

type
  TSDL_GetNumRenderDrivers_func = function(): cint32; cdecl;
var
  {**
   *  Get the number of 2D rendering drivers available for the current
   *  display.
   *
   *  A render driver is a set of code that handles rendering and texture
   *  management on a particular display.  Normally there is only one, but
   *  some drivers may have several available with different capabilities.
   *
   *   SDL_GetRenderDriverInfo()
   *   SDL_CreateRenderer()
   *}
  SDL_GetNumRenderDrivers : TSDL_GetNumRenderDrivers_func = Nil;

type
  TSDL_GetRenderDriverInfo_func = function(index: cint32; info: PSDL_RendererInfo): cint32; cdecl;
var
  {**
   *  Get information about a specific 2D rendering driver for the current
   *  display.
   *
   *   index The index of the driver to query information about.
   *   info  A pointer to an SDL_RendererInfo struct to be filled with
   *               information on the rendering driver.
   *
   *   0 on success, -1 if the index was out of range.
   *
   *   SDL_CreateRenderer()
   *}
  SDL_GetRenderDriverInfo : TSDL_GetRenderDriverInfo_func = Nil;

type
  TSDL_CreateWindowAndRenderer_func = function(width: cint32; height: cint32; window_flags: cuint32; window: PPSDL_Window; renderer: PPSDL_Renderer): cint32; cdecl;
var
  {**
   *  Create a window and default renderer
   *
   *   width    The width of the window
   *   height   The height of the window
   *   window_flags The flags used to create the window
   *   window   A pointer filled with the window, or NULL on error
   *   renderer A pointer filled with the renderer, or NULL on error
   *
   *   0 on success, or -1 on error
   *}
  SDL_CreateWindowAndRenderer : TSDL_CreateWindowAndRenderer_func = Nil;

type
  TSDL_CreateRenderer_func = function(window: PSDL_Window; index: cint32; flags: cuint32): PSDL_Renderer; cdecl;
var
  {**
   *  Create a 2D rendering context for a window.
   *
   *   window The window where rendering is displayed.
   *   index    The index of the rendering driver to initialize, or -1 to
   *                  initialize the first one supporting the requested flags.
   *   flags    ::SDL_RendererFlags.
   *
   *   A valid rendering context or NULL if there was an error.
   *
   *   SDL_CreateSoftwareRenderer()
   *   SDL_GetRendererInfo()
   *   SDL_DestroyRenderer()
   *}
  SDL_CreateRenderer : TSDL_CreateRenderer_func = Nil;

type
  TSDL_CreateSoftwareRenderer_func = function(surface: PSDL_Surface): PSDL_Renderer; cdecl;
var
  {**
   *  Create a 2D software rendering context for a surface.
   *
   *   surface The surface where rendering is done.
   *
   *   A valid rendering context or NULL if there was an error.
   *
   *   SDL_CreateRenderer()
   *   SDL_DestroyRenderer()
   *}
  SDL_CreateSoftwareRenderer : TSDL_CreateSoftwareRenderer_func = Nil;

type
  TSDL_GetRenderer_func = function(window: PSDL_Window): PSDL_Renderer; cdecl;
var
  {**
   *  Get the renderer associated with a window.
   *}
  SDL_GetRenderer : TSDL_GetRenderer_func = Nil;

type
  TSDL_RenderGetWindow_func = function(renderer: PSDL_Renderer): PSDL_Window; cdecl;
var
{**
 * Get the window associated with a renderer.
 *}
  SDL_RenderGetWindow : TSDL_RenderGetWindow_func = Nil;

type
  TSDL_GetRendererInfo_func = function(renderer: PSDL_Renderer; info: PSDL_RendererInfo): cint32; cdecl;
var
  {**
   *  Get information about a rendering context.
   *}
  SDL_GetRendererInfo : TSDL_GetRendererInfo_func = Nil;

type
  TSDL_GetRendererOutputSize_func = function(renderer: PSDL_Renderer; w: pcint; h: pcint): cint32; cdecl;
var
  {**
   *  Get the output size of a rendering context.
   *}
  SDL_GetRendererOutputSize : TSDL_GetRendererOutputSize_func = Nil;

type
  TSDL_CreateTexture_func = function(renderer: PSDL_Renderer; format: cuint32; access: cint32; w: cint32; h: cint32): PSDL_Texture; cdecl;
var
  {**
   *  Create a texture for a rendering context.
   *
   *   renderer The renderer.
   *   format The format of the texture.
   *   access One of the enumerated values in ::SDL_TextureAccess.
   *   w      The width of the texture in pixels.
   *   h      The height of the texture in pixels.
   *
   *   The created texture is returned, or 0 if no rendering context was
   *   active,  the format was unsupported, or the width or height were out
   *   of range.
   *
   *  SDL_QueryTexture()
   *  SDL_UpdateTexture()
   *  SDL_DestroyTexture()
   *}
  SDL_CreateTexture : TSDL_CreateTexture_func = Nil;

type
  TSDL_CreateTextureFromSurface_func = function(renderer: PSDL_Renderer; surface: PSDL_Surface): PSDL_Texture; cdecl;
var
  {**
   *  Create a texture from an existing surface.
   *
   *   renderer The renderer.
   *   surface The surface containing pixel data used to fill the texture.
   *
   *   The created texture is returned, or 0 on error.
   *
   *   The surface is not modified or freed by this function.
   *
   *   SDL_QueryTexture()
   *   SDL_DestroyTexture()
   *}
  SDL_CreateTextureFromSurface : TSDL_CreateTextureFromSurface_func = Nil;

type
  TSDL_QueryTexture_func = function(texture: PSDL_Texture; format: pcuint32; access: pcint; w: pcint; h: pcint): cint32; cdecl;
var
  {**
   *  Query the attributes of a texture
   *
   *   texture A texture to be queried.
   *   format  A pointer filled in with the raw format of the texture.  The
   *           actual format may differ, but pixel transfers will use this
   *           format.
   *   access  A pointer filled in with the actual access to the texture.
   *   w       A pointer filled in with the width of the texture in pixels.
   *   h       A pointer filled in with the height of the texture in pixels.
   *
   *   0 on success, or -1 if the texture is not valid.
   *}
  SDL_QueryTexture : TSDL_QueryTexture_func = Nil;

type
  TSDL_SetTextureColorMod_func = function(texture: PSDL_Texture; r: cuint8; g: cuint8; b: cuint8): cint32; cdecl;
var
  {**
   *  Set an additional color value used in render copy operations.
   *
   *   texture The texture to update.
   *   r       The red color value multiplied into copy operations.
   *   g       The green color value multiplied into copy operations.
   *   b       The blue color value multiplied into copy operations.
   *
   *   0 on success, or -1 if the texture is not valid or color modulation
   *   is not supported.
   *
   *   SDL_GetTextureColorMod()
   *}
  SDL_SetTextureColorMod : TSDL_SetTextureColorMod_func = Nil;

type
  TSDL_GetTextureColorMod_func = function(texture: PSDL_Texture; r: pcuint8; g: pcuint8; b: pcuint8): cint32; cdecl;
var
  {**
   *  Get the additional color value used in render copy operations.
   *
   *   texture The texture to query.
   *   r         A pointer filled in with the current red color value.
   *   g         A pointer filled in with the current green color value.
   *   b         A pointer filled in with the current blue color value.
   *
   *   0 on success, or -1 if the texture is not valid.
   *
   *   SDL_SetTextureColorMod()
   *}
  SDL_GetTextureColorMod : TSDL_GetTextureColorMod_func = Nil;

type
  TSDL_SetTextureAlphaMod_func = function(texture: PSDL_Texture; alpha: cuint8): cint32; cdecl;
var
  {**
   *  Set an additional alpha value used in render copy operations.
   *
   *   texture The texture to update.
   *   alpha     The alpha value multiplied into copy operations.
   *
   *   0 on success, or -1 if the texture is not valid or alpha modulation
   *   is not supported.
   *
   *   SDL_GetTextureAlphaMod()
   *}
  SDL_SetTextureAlphaMod : TSDL_SetTextureAlphaMod_func = Nil;

type
  TSDL_GetTextureAlphaMod_func = function(texture: PSDL_Texture; alpha: pcuint8): cint32; cdecl;
var
  {**
   *  Get the additional alpha value used in render copy operations.
   *
   *   texture The texture to query.
   *   alpha     A pointer filled in with the current alpha value.
   *
   *   0 on success, or -1 if the texture is not valid.
   *
   *   SDL_SetTextureAlphaMod()
   *}
  SDL_GetTextureAlphaMod : TSDL_GetTextureAlphaMod_func = Nil;

type
  TSDL_SetTextureBlendMode_func = function(texture: PSDL_Texture; blendMode: TSDL_BlendMode): cint32; cdecl;
var
  {**
   *   Set the blend mode used for texture copy operations.
   *
   *   texture The texture to update.
   *   blendMode ::SDL_BlendMode to use for texture blending.
   *
   *   0 on success, or -1 if the texture is not valid or the blend mode is
   *   not supported.
   *
   *   If the blend mode is not supported, the closest supported mode is
   *   chosen.
   *
   *   SDL_GetTextureBlendMode()
   *}
  SDL_SetTextureBlendMode : TSDL_SetTextureBlendMode_func = Nil;

type
  TSDL_GetTextureBlendMode_func = function(texture: PSDL_Texture; blendMode: PSDL_BlendMode): cint32; cdecl;
var
  {**
   *  Get the blend mode used for texture copy operations.
   *
   *   texture   The texture to query.
   *   blendMode A pointer filled in with the current blend mode.
   *
   *   0 on success, or -1 if the texture is not valid.
   *
   *   SDL_SetTextureBlendMode()
   *}
  SDL_GetTextureBlendMode : TSDL_GetTextureBlendMode_func = Nil;

type
  TSDL_SetTextureScaleMode_func = function(texture: PSDL_Texture; scaleMode: TSDL_ScaleMode): cint; cdecl;
var
{**
 * Set the scale mode used for texture scale operations.
 * If the scale mode is not supported, the closest supported mode is chosen.
 *}
  SDL_SetTextureScaleMode : TSDL_SetTextureScaleMode_func = Nil;

type
  TSDL_GetTextureScaleMode_func = function(texture: PSDL_Texture; scaleMode: PSDL_ScaleMode): cint; cdecl;
var
{**
 * Get the scale mode used for texture scale operations.
 *}
  SDL_GetTextureScaleMode : TSDL_GetTextureScaleMode_func = Nil;

type
  TSDL_SetTextureUserData_func = function(texture: PSDL_Texture; userdata: Pointer): cint; cdecl;
var
{**
 * Associate a user-specified pointer with a texture.
 *}
  SDL_SetTextureUserData : TSDL_SetTextureUserData_func = Nil;

type
  TSDL_GetTextureUserData_func = function(texture: PSDL_Texture): Pointer; cdecl;
var
{**
 * Get the user-specified pointer associated with a texture.
 *}
  SDL_GetTextureUserData : TSDL_GetTextureUserData_func = Nil;

type
  TSDL_UpdateTexture_func = function(texture: PSDL_Texture; rect: PSDL_Rect; pixels: Pointer; pitch: cint32): cint32; cdecl;
var
  {**
   *  Update the given texture rectangle with new pixel data.
   *
   *   texture   The texture to update
   *   rect      A pointer to the rectangle of pixels to update, or NULL to
   *                   update the entire texture.
   *   pixels    The raw pixel data.
   *   pitch     The number of bytes between rows of pixel data.
   *
   *   0 on success, or -1 if the texture is not valid.
   *
   *   This is a fairly slow function.
   *}
  SDL_UpdateTexture : TSDL_UpdateTexture_func = Nil;

type
  TSDL_LockTexture_func = function(texture: PSDL_Texture; const rect: PSDL_Rect; pixels: PPointer; pitch: pcint): cint; cdecl;
var
  {**
   *  Lock a portion of the texture for write-only pixel access.
   *
   *   texture   The texture to lock for access, which was created with
   *             SDL_TEXTUREACCESS_STREAMING.
   *   rect      A pointer to the rectangle to lock for access. If the rect
   *             is NULL, the entire texture will be locked.
   *   pixels    This is filled in with a pointer to the locked pixels,
   *             appropriately offset by the locked area.
   *   pitch     This is filled in with the pitch of the locked pixels.
   *
   *   0 on success, or -1 if the texture is not valid or was not created with ::SDL_TEXTUREACCESS_STREAMING.
   *
   *   SDL_UnlockTexture()
   *}
  SDL_LockTexture : TSDL_LockTexture_func = Nil;


type
  TSDL_LockTextureToSurface_func = function(texture: PSDL_Texture; const rect: PSDL_Rect; surface: PPSDL_Surface): cint; cdecl;
var
{**
 *  \brief Lock a portion of the texture for write-only pixel access.
 *         Expose it as a SDL surface.
 *
 *  \param texture   The texture to lock for access, which was created with
 *                   ::SDL_TEXTUREACCESS_STREAMING.
 *  \param rect      A pointer to the rectangle to lock for access. If the rect
 *                   is NULL, the entire texture will be locked.
 *  \param surface   This is filled in with a SDL surface representing the locked area
 *                   Surface is freed internally after calling SDL_UnlockTexture or SDL_DestroyTexture.
 *
 *  \return 0 on success, or -1 if the texture is not valid or was not created with ::SDL_TEXTUREACCESS_STREAMING.
 *
 *  \sa SDL_UnlockTexture()
 *}
  SDL_LockTextureToSurface : TSDL_LockTextureToSurface_func = Nil;


type
  TSDL_UnlockTexture_proc = procedure(texture: PSDL_Texture); cdecl;
var
  {**
   *  Unlock a texture, uploading the changes to video memory, if needed.
   *
   *   SDL_LockTexture()
   *}
  SDL_UnlockTexture : TSDL_UnlockTexture_proc = Nil;

type
  TSDL_RenderTargetSupported_func = function(renderer: PSDL_Renderer): Boolean; cdecl;
var
  {**
   *  Determines whether a window supports the use of render targets
   *
   *  renderer The renderer that will be checked
   *
   *  SDL_TRUE if supported, SDL_FALSE if not.
   *}
  SDL_RenderTargetSupported : TSDL_RenderTargetSupported_func = Nil;

type
  TSDL_SetRenderTarget_func = function(renderer: PSDL_Renderer; texture: PSDL_Texture): cint32; cdecl;
var
  {**
   *  Set a texture as the current rendering target.
   *
   *  renderer The renderer.
   *  texture The targeted texture, which must be created with the SDL_TEXTUREACCESS_TARGET flag, or NULL for the default render target
   *
   *  0 on success, or -1 on error
   *
   *   SDL_GetRenderTarget()
   *}
  SDL_SetRenderTarget : TSDL_SetRenderTarget_func = Nil;

type
  TSDL_GetRenderTarget_func = function(renderer: PSDL_Renderer): PSDL_Texture; cdecl;
var
  {**
   *  Get the current render target or NULL for the default render target.
   *
   *  The current render target
   *
   *   SDL_SetRenderTarget()
   *}
  SDL_GetRenderTarget : TSDL_GetRenderTarget_func = Nil;

type
  TSDL_RenderSetLogicalSize_func = function(renderer: PSDL_Renderer; w: cint32; h: cint32): cint32; cdecl;
var
  {**
   *  Set device independent resolution for rendering
   *
   *   renderer The renderer for which resolution should be set.
   *   w      The width of the logical resolution
   *   h      The height of the logical resolution
   *
   *  This function uses the viewport and scaling functionality to allow a fixed logical
   *  resolution for rendering, regardless of the actual output resolution.  If the actual
   *  output resolution doesn't have the same aspect ratio the output rendering will be
   *  centered within the output display.
   *
   *  If the output display is a window, mouse events in the window will be filtered
   *  and scaled so they seem to arrive within the logical resolution.
   *
   *   If this function results in scaling or subpixel drawing by the
   *   rendering backend, it will be handled using the appropriate
   *   quality hints.
   *
   *   SDL_RenderGetLogicalSize()
   *   SDL_RenderSetScale()
   *   SDL_RenderSetViewport()
   *}
  SDL_RenderSetLogicalSize : TSDL_RenderSetLogicalSize_func = Nil;

type
  TSDL_RenderGetLogicalSize_proc = procedure(renderer: PSDL_Renderer; w: pcint; h: pcint); cdecl;
var
  {**
   *  Get device independent resolution for rendering
   *
   *   renderer The renderer from which resolution should be queried.
   *   w      A pointer filled with the width of the logical resolution
   *   h      A pointer filled with the height of the logical resolution
   *
   *   SDL_RenderSetLogicalSize()
   *}
  SDL_RenderGetLogicalSize : TSDL_RenderGetLogicalSize_proc = Nil;

type
  TSDL_RenderSetIntegerScale_func = function(renderer: PSDL_Renderer; enable : TSDL_bool): cint32; cdecl;
var
{**
 *  \brief Set whether to force integer scales for resolution-independent rendering
 *
 *  \param renderer The renderer for which integer scaling should be set.
 *  \param enable   Enable or disable integer scaling
 *
 *  This function restricts the logical viewport to integer values - that is, when
 *  a resolution is between two multiples of a logical size, the viewport size is
 *  rounded down to the lower multiple.
 *
 *  \sa SDL_RenderSetLogicalSize()
 *}
  SDL_RenderSetIntegerScale : TSDL_RenderSetIntegerScale_func = Nil;

type
  TSDL_RenderGetIntegerScale_func = function(renderer: PSDL_Renderer): TSDL_bool; cdecl;
var
{**
 *  \brief Get whether integer scales are forced for resolution-independent rendering
 *
 *  \param renderer The renderer from which integer scaling should be queried.
 *
 *  \sa SDL_RenderSetIntegerScale()
 *}
  SDL_RenderGetIntegerScale : TSDL_RenderGetIntegerScale_func = Nil;

type
  TSDL_RenderSetViewport_func = function(renderer: PSDL_Renderer; const rect: PSDL_Rect): cint32; cdecl;
var
  {**
   *  Set the drawing area for rendering on the current target.
   *
   *   renderer The renderer for which the drawing area should be set.
   *   rect The rectangle representing the drawing area, or NULL to set the viewport to the entire target.
   *
   *  The x,y of the viewport rect represents the origin for rendering.
   *
   *   0 on success, or -1 on error
   *
   *  If the window associated with the renderer is resized, the viewport is automatically reset.
   *
   *   SDL_RenderGetViewport()
   *   SDL_RenderSetLogicalSize()
   *}
  SDL_RenderSetViewport : TSDL_RenderSetViewport_func = Nil;

type
  TSDL_RenderGetViewport_proc = procedure(renderer: PSDL_Renderer; rect: PSDL_Rect); cdecl;
var
  {**
   *  Get the drawing area for the current target.
   *
   *   SDL_RenderSetViewport()
   *}
  SDL_RenderGetViewport : TSDL_RenderGetViewport_proc = Nil;

type
  TSDL_RenderSetClipRect_func = function(renderer: PSDL_Renderer; rect: PSDL_Rect): cint32; cdecl;
var
  {**
   *  Set the clip rectangle for the current target.
   *
   *   renderer The renderer for which clip rectangle should be set.
   *   rect   A pointer to the rectangle to set as the clip rectangle, or
   *          NULL to disable clipping.
   *
   *   0 on success, or -1 on error
   *
   *   SDL_RenderGetClipRect()
   *}
  SDL_RenderSetClipRect : TSDL_RenderSetClipRect_func = Nil;

type
  TSDL_RenderGetClipRect_proc = procedure(renderer: PSDL_Renderer; rect: PSDL_Rect); cdecl;
var
  {**
   *  Get the clip rectangle for the current target.
   *
   *   renderer The renderer from which clip rectangle should be queried.
   *   rect   A pointer filled in with the current clip rectangle, or
   *          an empty rectangle if clipping is disabled.
   *
   *   SDL_RenderSetClipRect()
   *}
  SDL_RenderGetClipRect : TSDL_RenderGetClipRect_proc = Nil;

type
  TSDL_RenderIsClipEnabled_func = function(renderer: PSDL_Renderer): TSDL_Bool; cdecl;
var
  {**
   *  \brief Get whether clipping is enabled on the given renderer.
   *
   *  \param renderer The renderer from which clip state should be queried.
   *
   *  \sa SDL_RenderGetClipRect()
   *}
  SDL_RenderIsClipEnabled : TSDL_RenderIsClipEnabled_func = Nil;


type
  TSDL_RenderSetScale_func = function(renderer: PSDL_Renderer; scaleX: cfloat; scaleY: cfloat): cint32; cdecl;
var
  {**
   *  Set the drawing scale for rendering on the current target.
   *
   *   renderer The renderer for which the drawing scale should be set.
   *   scaleX The horizontal scaling factor
   *   scaleY The vertical scaling factor
   *
   *  The drawing coordinates are scaled by the x/y scaling factors
   *  before they are used by the renderer.  This allows resolution
   *  independent drawing with a single coordinate system.
   *
   *  If this results in scaling or subpixel drawing by the
   *  rendering backend, it will be handled using the appropriate
   *  quality hints.  For best results use integer scaling factors.
   *
   *   SDL_RenderGetScale()
   *   SDL_RenderSetLogicalSize()
   *}
  SDL_RenderSetScale : TSDL_RenderSetScale_func = Nil;

type
  TSDL_RenderGetScale_proc = procedure(renderer: PSDL_Renderer; scaleX: pcfloat; scaleY: pcfloat); cdecl;
var
  {**
   *  Get the drawing scale for the current target.
   *
   *   renderer The renderer from which drawing scale should be queried.
   *   scaleX A pointer filled in with the horizontal scaling factor
   *   scaleY A pointer filled in with the vertical scaling factor
   *
   *   SDL_RenderSetScale()
   *}
  SDL_RenderGetScale : TSDL_RenderGetScale_proc = Nil;

type
  TSDL_RenderWindowToLogical_proc = procedure(renderer: PSDL_Renderer; windowX, windowY: cint; logicalX, logicalY: PSingle); cdecl;
var
{**
 * Get logical coordinates of point in renderer when given real coordinates of
 * point in window. Logical coordinates will differ from real coordinates when
 * render is scaled and logical renderer size set.
 *}
  SDL_RenderWindowToLogical : TSDL_RenderWindowToLogical_proc = Nil;

type
  TSDL_RenderLogicalToWindow_proc = procedure(renderer: PSDL_Renderer; logicalX, logicalY: Single; windowX, windowY: Pcint); cdecl;
var
{**
 * Get real coordinates of point in window when given logical coordinates of
 * point in renderer. Logical coordinates will differ from real coordinate
 * when render is scaled and logical renderer size set.
 *}
  SDL_RenderLogicalToWindow : TSDL_RenderLogicalToWindow_proc = Nil;

type
  TSDL_SetRenderDrawColor_func = function(renderer: PSDL_Renderer; r: cuint8; g: cuint8; b: cuint8; a: cuint8): cint32; cdecl;
var
  {**
   *  Set the color used for drawing operations (Rect, Line and Clear).
   *
   *   renderer The renderer for which drawing color should be set.
   *   r The red value used to draw on the rendering target.
   *   g The green value used to draw on the rendering target.
   *   b The blue value used to draw on the rendering target.
   *   a The alpha value used to draw on the rendering target, usually
   *     SDL_ALPHA_OPAQUE (255).
   *
   *   0 on success, or -1 on error
   *}
  SDL_SetRenderDrawColor : TSDL_SetRenderDrawColor_func = Nil;

type
  TSDL_GetRenderDrawColor_func = function(renderer: PSDL_Renderer; r: pcuint8; g: pcuint8; b: pcuint8; a: pcuint8): cint32; cdecl;
var
  {**
   *  Get the color used for drawing operations (Rect, Line and Clear).
   *
   *   renderer The renderer from which drawing color should be queried.
   *   r A pointer to the red value used to draw on the rendering target.
   *   g A pointer to the green value used to draw on the rendering target.
   *   b A pointer to the blue value used to draw on the rendering target.
   *   a A pointer to the alpha value used to draw on the rendering target,
   *     usually SDL_ALPHA_OPAQUE (255).
   *
   *   0 on success, or -1 on error
   *}
  SDL_GetRenderDrawColor : TSDL_GetRenderDrawColor_func = Nil;

type
  TSDL_SetRenderDrawBlendMode_func = function(renderer: PSDL_Renderer; blendMode: TSDL_BlendMode): cint32; cdecl;
var
  {**
   *  Set the blend mode used for drawing operations (Fill and Line).
   *
   *   renderer The renderer for which blend mode should be set.
   *   blendMode SDL_BlendMode to use for blending.
   *
   *   0 on success, or -1 on error
   *
   *   If the blend mode is not supported, the closest supported mode is
   *        chosen.
   *
   *   SDL_GetRenderDrawBlendMode()
   *}
  SDL_SetRenderDrawBlendMode : TSDL_SetRenderDrawBlendMode_func = Nil;

type
  TSDL_GetRenderDrawBlendMode_func = function(renderer: PSDL_Renderer; blendMode: PSDL_BlendMode): cint32; cdecl;
var
  {**
   *  Get the blend mode used for drawing operations.
   *
   *   renderer The renderer from which blend mode should be queried.
   *   blendMode A pointer filled in with the current blend mode.
   *
   *   0 on success, or -1 on error
   *
   *   SDL_SetRenderDrawBlendMode()
   *}
  SDL_GetRenderDrawBlendMode : TSDL_GetRenderDrawBlendMode_func = Nil;

type
  TSDL_RenderClear_func = function(renderer: PSDL_Renderer): cint32; cdecl;
var
  {**
   *  Clear the current rendering target with the drawing color
   *
   *  This function clears the entire rendering target, ignoring the viewport.
   *
   *   0 on success, or -1 on error
   *}
  SDL_RenderClear : TSDL_RenderClear_func = Nil;

type
  TSDL_RenderDrawPoint_func = function(renderer: PSDL_Renderer; x: cint32; y: cint32): cint32; cdecl;
var
  {**
   *  Draw a point on the current rendering target.
   *
   *   renderer The renderer which should draw a point.
   *   x The x coordinate of the point.
   *   y The y coordinate of the point.
   *
   *   0 on success, or -1 on error
   *}
  SDL_RenderDrawPoint : TSDL_RenderDrawPoint_func = Nil;

type
  TSDL_RenderDrawPointF_func = function(renderer: PSDL_Renderer; x, y: single): cint32 cdecl;
var
  {**
   *  Draw a point on the current rendering target.
   *
   *    renderer The renderer which should draw a point.
   *    x        The x coordinate of the point.
   *    y        The y coordinate of the point.
   *
   *    0 on success, or -1 on error
   *}
  SDL_RenderDrawPointF : TSDL_RenderDrawPointF_func = Nil;


type
  TSDL_RenderDrawPoints_func = function(renderer: PSDL_Renderer; points: PSDL_Point; count: cint32): cint32; cdecl;
var
  {**
   *  Draw multiple points on the current rendering target.
   *
   *   renderer The renderer which should draw multiple points.
   *   points The points to draw
   *   count The number of points to draw
   *
   *   0 on success, or -1 on error
   *}
  SDL_RenderDrawPoints : TSDL_RenderDrawPoints_func = Nil;

type
  TSDL_RenderDrawPointsF_func = function(renderer: PSDL_Renderer; points: PSDL_FPoint; count: cint32): cint32 cdecl;
var
  {**
   *  Draw multiple points on the current rendering target.
   *
   *    renderer The renderer which should draw multiple points.
   *    points   The points to draw
   *    count    The number of points to draw
   *
   *    0 on success, or -1 on error
   *}
  SDL_RenderDrawPointsF : TSDL_RenderDrawPointsF_func = Nil;


type
  TSDL_RenderDrawLine_func = function(renderer: PSDL_Renderer; x1: cint32; y1: cint32; x2: cint32; y2: cint32): cint32; cdecl;
var
  {**
   *  Draw a line on the current rendering target.
   *
   *   renderer The renderer which should draw a line.
   *   x1 The x coordinate of the start point.
   *   y1 The y coordinate of the start point.
   *   x2 The x coordinate of the end point.
   *   y2 The y coordinate of the end point.
   *
   *   0 on success, or -1 on error
   *}
  SDL_RenderDrawLine : TSDL_RenderDrawLine_func = Nil;

type
  TSDL_RenderDrawLineF_func = function(renderer: PSDL_Renderer; x1, y1, x2, y2: single): cint32 cdecl;
var
  {**
   *  Draw a line on the current rendering target.
   *
   *    renderer The renderer which should draw a line.
   *    x1       The x coordinate of the start point.
   *    y1       The y coordinate of the start point.
   *    x2       The x coordinate of the end point.
   *    y2       The y coordinate of the end point.
   *
   *  0 on success, or -1 on error
   *}
  SDL_RenderDrawLineF : TSDL_RenderDrawLineF_func = Nil;


type
  TSDL_RenderDrawLines_func = function(renderer: PSDL_Renderer; points: PSDL_Point; count: cint32): cint32; cdecl;
var
  {**
   *  \brief Draw a series of connected lines on the current rendering target.
   *
   *  \param renderer The renderer which should draw multiple lines.
   *  \param points The points along the lines
   *  \param count The number of points, drawing count-1 lines
   *
   *  \return 0 on success, or -1 on error
   *}
  SDL_RenderDrawLines : TSDL_RenderDrawLines_func = Nil;

type
  TSDL_RenderDrawLinesF_func = function(renderer: PSDL_Renderer; points: PSDL_FPoint; count: cint32): cint32 cdecl;
var
  {**
   *  Draw a series of connected lines on the current rendering target.
   *
   *    renderer The renderer which should draw multiple lines.
   *    points   The points along the lines
   *    count    The number of points, drawing count-1 lines
   *
   *    0 on success, or -1 on error
   *}
  SDL_RenderDrawLinesF : TSDL_RenderDrawLinesF_func = Nil;


type
  TSDL_RenderDrawRect_func = function(renderer: PSDL_Renderer; rect: PSDL_Rect): cint32; cdecl;
var
  {**
   *  Draw a rectangle on the current rendering target.
   *
   *   renderer The renderer which should draw a rectangle.
   *   rect A pointer to the destination rectangle, or NULL to outline the entire rendering target.
   *
   *   0 on success, or -1 on error
   *}
  SDL_RenderDrawRect : TSDL_RenderDrawRect_func = Nil;

type
  TSDL_RenderDrawRectF_func = function(renderer: PSDL_Renderer; rect: PSDL_FRect): cint32 cdecl;
var
  {**
   *  Draw a rectangle on the current rendering target.
   *
   *    renderer The renderer which should draw a rectangle.
   *    rect     A pointer to the destination rectangle, or NULL to outline the entire rendering target.
   *
   *    0 on success, or -1 on error
   *}
  SDL_RenderDrawRectF : TSDL_RenderDrawRectF_func = Nil;


type
  TSDL_RenderDrawRects_func = function(renderer: PSDL_Renderer; rects: PSDL_Rect; count: cint32): cint32; cdecl;
var
  {**
   *  Draw some number of rectangles on the current rendering target.
   *
   *   renderer The renderer which should draw multiple rectangles.
   *   rects A pointer to an array of destination rectangles.
   *   count The number of rectangles.
   *
   *   0 on success, or -1 on error
   *}
  SDL_RenderDrawRects : TSDL_RenderDrawRects_func = Nil;

type
  TSDL_RenderDrawRectsF_func = function(renderer: PSDL_Renderer; rects: PSDL_FRect; count: cint32): cint32 cdecl;
var
  {**
   *  Draw some number of rectangles on the current rendering target.
   *
   *    renderer The renderer which should draw multiple rectangles.
   *    rects    A pointer to an array of destination rectangles.
   *    count    The number of rectangles.
   *
   *    0 on success, or -1 on error
   *}
  SDL_RenderDrawRectsF : TSDL_RenderDrawRectsF_func = Nil;


type
  TSDL_RenderFillRect_func = function(renderer: PSDL_Renderer; rect: PSDL_Rect): cint32; cdecl;
var
  {**
   *  Fill a rectangle on the current rendering target with the drawing color.
   *
   *   renderer The renderer which should fill a rectangle.
   *   rect A pointer to the destination rectangle, or NULL for the entire
   *        rendering target.
   *
   *   0 on success, or -1 on error
   *}
  SDL_RenderFillRect : TSDL_RenderFillRect_func = Nil;

type
  TSDL_RenderFillRectF_func = function(renderer: PSDL_Renderer; rect: PSDL_FRect): cint32 cdecl;
var
  {**
   *  Fill a rectangle on the current rendering target with the drawing color.
   *
   *    renderer The renderer which should fill a rectangle.
   *    rect     A pointer to the destination rectangle, or NULL for the entire rendering target.
   *
   *    0 on success, or -1 on error
   *}
  SDL_RenderFillRectF : TSDL_RenderFillRectF_func = Nil;


type
  TSDL_RenderFillRects_func = function(renderer: PSDL_Renderer; rects: PSDL_Rect; count: cint32): cint32; cdecl;
var
  {**
   *  Fill some number of rectangles on the current rendering target with the drawing color.
   *
   *   renderer The renderer which should fill multiple rectangles.
   *   rects A pointer to an array of destination rectangles.
   *   count The number of rectangles.
   *
   *   0 on success, or -1 on error
   *}
  SDL_RenderFillRects : TSDL_RenderFillRects_func = Nil;

type
  TSDL_RenderFillRectsF_func = function(renderer: PSDL_Renderer; rects: PSDL_FRect; count: cint32): cint32 cdecl;
var
  {**
   *  Fill some number of rectangles on the current rendering target with the drawing color.
   *
   *    renderer The renderer which should fill multiple rectangles.
   *    rects    A pointer to an array of destination rectangles.
   *    count    The number of rectangles.
   *
   *    0 on success, or -1 on error
   *}
  SDL_RenderFillRectsF : TSDL_RenderFillRectsF_func = Nil;


type
  TSDL_RenderCopy_func = function(renderer: PSDL_Renderer; texture: PSDL_Texture; srcrect: PSDL_Rect; dstrect: PSDL_Rect): cint32; cdecl;
var
  {**
   *  Copy a portion of the texture to the current rendering target.
   *
   *   renderer The renderer which should copy parts of a texture.
   *   texture The source texture.
   *   srcrect   A pointer to the source rectangle, or NULL for the entire
   *             texture.
   *   dstrect   A pointer to the destination rectangle, or NULL for the
   *             entire rendering target.
   *
   *   0 on success, or -1 on error
   *}
  SDL_RenderCopy : TSDL_RenderCopy_func = Nil;

type
  TSDL_RenderCopyF_func = function(renderer: PSDL_Renderer; texture: PSDL_Texture; srcrect: PSDL_Rect; dstrect: PSDL_FRect): cint32 cdecl;
var
  {**
   *  Copy a portion of the texture to the current rendering target.
   *
   *    renderer The renderer which should copy parts of a texture.
   *    texture  The source texture.
   *    srcrect  A pointer to the source rectangle, or NIL for the entire texture.
   *    dstrect  A pointer to the destination rectangle, or NIL for the entire rendering target.
   *
   *    0 on success, or -1 on error
   *}
  SDL_RenderCopyF : TSDL_RenderCopyF_func = Nil;


type
  TSDL_RenderCopyEx_func = function(renderer: PSDL_Renderer; texture: PSDL_Texture; const srcrect: PSDL_Rect; dstrect: PSDL_Rect; angle: cdouble; center: PSDL_Point; flip: TSDL_RenderFlip): cint32; cdecl;
var
  {**
   *  Copy a portion of the source texture to the current rendering target, rotating it by angle around the given center
   *
   *   renderer The renderer which should copy parts of a texture.
   *   texture The source texture.
   *   srcrect   A pointer to the source rectangle, or NULL for the entire
   *                   texture.
   *   dstrect   A pointer to the destination rectangle, or NULL for the
   *                   entire rendering target.
   *   angle    An angle in degrees that indicates the rotation that will be applied to dstrect
   *   center   A pointer to a point indicating the point around which dstrect will be rotated (if NULL, rotation will be done aroud dstrect.w/2, dstrect.h/2)
   *   flip     An SDL_RendererFlip value stating which flipping actions should be performed on the texture
   *
   *   0 on success, or -1 on error
   *}
  SDL_RenderCopyEx : TSDL_RenderCopyEx_func = Nil;

type
  TSDL_RenderCopyExF_func = function(renderer: PSDL_Renderer; texture: PSDL_Texture; const srcrect: PSDL_Rect; dstrect: PSDL_FRect; angle: cdouble; center: PSDL_FPoint; flip: TSDL_RenderFlip): cint32 cdecl;
var
  {**
   *  Copy a portion of the source texture to the current rendering target, rotating it by angle around the given center
   *
   *    renderer The renderer which should copy parts of a texture.
   *    texture  The source texture.
   *    srcrect  A pointer to the source rectangle, or NIL for the entire texture.
   *    dstrect  A pointer to the destination rectangle, or NIL for the entire rendering target.
   *    angle    An angle in degrees that indicates the rotation that will be applied to dstrect, rotating it in a clockwise direction
   *    center   A pointer to a point indicating the point around which dstrect will be rotated (if NIL, rotation will be done around dstrect.w/2, dstrect.h/2).
   *    flip     An SDL_RendererFlip value stating which flipping actions should be performed on the texture
   *
   *    0 on success, or -1 on error
   *}
  SDL_RenderCopyExF : TSDL_RenderCopyExF_func = Nil;


type
  TSDL_RenderGeometry_func = function( renderer: PSDL_Renderer; texture: PSDL_Texture; Const vertices: PSDL_Vertex; num_vertices: cint; Const indices: Pcint; num_indices: cint ): cint; cdecl;
var
{**
 * Render a list of triangles, optionally using a texture and indices into the
 * vertex array. Color and alpha modulation is done per vertex.
 * SDL_SetTextureColorMod and SDL_SetTextureAlphaMod are ignored.
 *}
  SDL_RenderGeometry : TSDL_RenderGeometry_func = Nil;

type
  TSDL_RenderGeometryRaw_func = function( renderer: PSDL_Renderer; texture: PSDL_Texture; Const xy: PSingle; xy_stride: cint; Const color: PSDL_Color; color_stride: cint; Const uv: PSingle; uv_stride: cint; num_vertices: cint; Const indices: Pointer; num_indices, size_indices: cint ): cint; cdecl;
var
{**
 * Render a list of triangles, optionally using a texture and indices into the
 * vertex arrays. Color and alpha modulation is done per vertex.
 * SDL_SetTextureColorMod and SDL_SetTextureAlphaMod are ignored.
 *}
  SDL_RenderGeometryRaw : TSDL_RenderGeometryRaw_func = Nil;

type
  TSDL_RenderReadPixels_func = function(renderer: PSDL_Renderer; rect: PSDL_Rect; format: cuint32; pixels: Pointer; pitch: cint32): cint32; cdecl;
var
  {**
   *  Read pixels from the current rendering target.
   *
   *   renderer The renderer from which pixels should be read.
   *   rect   A pointer to the rectangle to read, or NULL for the entire
   *                render target.
   *   format The desired format of the pixel data, or 0 to use the format
   *                of the rendering target
   *   pixels A pointer to be filled in with the pixel data
   *   pitch  The pitch of the pixels parameter.
   *
   *   0 on success, or -1 if pixel reading is not supported.
   *
   *   This is a very slow operation, and should not be used frequently.
   *}
  SDL_RenderReadPixels : TSDL_RenderReadPixels_func = Nil;

type
  TSDL_RenderPresent_proc = procedure(renderer: PSDL_Renderer); cdecl;
var
  {**
   *  Update the screen with rendering performed.
   *}
  SDL_RenderPresent : TSDL_RenderPresent_proc = Nil;

type
  TSDL_DestroyTexture_proc = procedure(texture: PSDL_Texture); cdecl;
var
  {**
   *  Destroy the specified texture.
   *
   *   SDL_CreateTexture()
   *   SDL_CreateTextureFromSurface()
   *}
  SDL_DestroyTexture : TSDL_DestroyTexture_proc = Nil;

type
  TSDL_DestroyRenderer_proc = procedure(renderer: PSDL_Renderer); cdecl;
var
  {**
   *  Destroy the rendering context for a window and free associated
   *  textures.
   *
   *   SDL_CreateRenderer()
   *}
  SDL_DestroyRenderer : TSDL_DestroyRenderer_proc = Nil;

type
  TSDL_RenderFlush_func = function(renderer: PSDL_Renderer): cint; cdecl;
var
{**
 * Force the rendering context to flush any pending commands to the underlying
 * rendering API.
 *
 * You do not need to (and in fact, shouldn't) call this function unless you
 * are planning to call into OpenGL/Direct3D/Metal/whatever directly in
 * addition to using an SDL_Renderer.
 *
 * This is for a very-specific case: if you are using SDL's render API, you
 * asked for a specific renderer backend (OpenGL, Direct3D, etc), you set
 * SDL_HINT_RENDER_BATCHING to "1", and you plan to make OpenGL/D3D/whatever
 * calls in addition to SDL render API calls. If all of this applies, you
 * should call SDL_RenderFlush() between calls to SDL's render API and the
 * low-level API you're using in cooperation.
 *
 * In all other cases, you can ignore this function. This is only here to get
 * maximum performance out of a specific situation. In all other cases, SDL
 * will do the right thing, perhaps at a performance loss.
 *
 * This function is first available in SDL 2.0.10, and is not needed in 2.0.9
 * and earlier, as earlier versions did not queue rendering commands at all,
 * instead flushing them to the OS immediately.
 *}
  SDL_RenderFlush : TSDL_RenderFlush_func = Nil;

type
  TSDL_GL_BindTexture_func = function(texture: PSDL_Texture; texw: pcfloat; texh: pcfloat): cint32; cdecl;
var
  {**
   *  Bind the texture to the current OpenGL/ES/ES2 context for use with
   *  OpenGL instructions.
   *
   *   texture  The SDL texture to bind
   *   texw     A pointer to a float that will be filled with the texture width
   *   texh     A pointer to a float that will be filled with the texture height
   *
   *   0 on success, or -1 if the operation is not supported
   *}
  SDL_GL_BindTexture : TSDL_GL_BindTexture_func = Nil;

type
  TSDL_GL_UnbindTexture_func = function(texture: PSDL_Texture): cint32; cdecl;
var
  {**
   *  Unbind a texture from the current OpenGL/ES/ES2 context.
   *
   *   texture  The SDL texture to unbind
   *
   *   0 on success, or -1 if the operation is not supported
   *}
  SDL_GL_UnbindTexture : TSDL_GL_UnbindTexture_func = Nil;

type
  TSDL_RenderGetMetalLayer_func = function(renderer: PSDL_Renderer): Pointer; cdecl;
var
{**
 * Get the CAMetalLayer associated with the given Metal renderer.
 *
 * This function returns a raw Pointer, so SDL doesn't have to include Metal's headers,
 * but it can be safely cast to a pointer to `CAMetalLayer`.
 *
 *}
  SDL_RenderGetMetalLayer : TSDL_RenderGetMetalLayer_func = Nil;


type
  TSDL_RenderGetMetalCommandEncoder_func = function(renderer: PSDL_Renderer): Pointer; cdecl;
var
{**
 * Get the Metal command encoder for the current frame
 *
 * This function returns a raw Pointer, so SDL doesn't have to include Metal's headers,
 * but it can be safely cast to an `id<MTLRenderCommandEncoder>`.
 *
 * Note that as of SDL 2.0.18, this will return NULL if Metal refuses to give
 * SDL a drawable to render to, which might happen if the window is
 * hidden/minimized/offscreen. This doesn't apply to command encoders for
 * render targets, just the window's backbacker. Check your return values!
 *}
  SDL_RenderGetMetalCommandEncoder : TSDL_RenderGetMetalCommandEncoder_func = Nil;


type
  TSDL_RenderSetVSync_func = function(renderer: PSDL_Renderer; vsync: cint): cint; cdecl;
var
{**
 * Toggle VSync of the given renderer.
 *}
  SDL_RenderSetVSync : TSDL_RenderSetVSync_func = Nil;

type
  TSDL_UpdateYUVTexture_func = function(texture: PSDL_Texture; rect: PSDL_Rect; Yplane: pcuint8; Ypitch: cint32; Uplane: pcuint8; UPitch: cint32; Vplane: pcuint8; VPitch: cint32):cint32;
   cdecl;
var
  {**
   *  Update a rectangle within a planar YV12 or IYUV texture with new pixel data.
   *
   *  texture   The texture to update
   *  rect      A pointer to the rectangle of pixels to update, or NULL to update the entire texture.
   *  Yplane    The raw pixel data for the Y plane.
   *  Ypitch    The number of bytes between rows of pixel data for the Y plane.
   *  Uplane    The raw pixel data for the U plane.
   *  Upitch    The number of bytes between rows of pixel data for the U plane.
   *  Vplane    The raw pixel data for the V plane.
   *  Vpitch    The number of bytes between rows of pixel data for the V plane.
   *
   *  0 on success, or -1 if the texture is not valid.
   *
   *  You can use SDL_UpdateTexture() as long as your pixel data is
   *  a contiguous block of Y and U/V planes in the proper order, but
   *  this function is available if your pixel data is not contiguous.
   *}
  SDL_UpdateYUVTexture : TSDL_UpdateYUVTexture_func = Nil;

type
  TSDL_UpdateNVTexture_func = function( texture: PSDL_Texture; Const rect: PSDL_Rect; Const Yplane: Pcuint8; Ypitch: cint; Const UVplane: Pcuint8; UVpitch: cint ): cint; cdecl;
var
{**
 * Update a rectangle within a planar NV12 or NV21 texture with new pixels.
 *
 * You can use SDL_UpdateTexture() as long as your pixel data is a contiguous
 * block of NV12/21 planes in the proper order, but this function is available
 * if your pixel data is not contiguous.
 *}
  SDL_UpdateNVTexture : TSDL_UpdateNVTexture_func = Nil;
