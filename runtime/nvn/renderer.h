// Interface between the NVN executor (renderer.m) and the Metal plumbing (metal.m).
#pragma once
#ifdef __OBJC__
#import <Metal/Metal.h>
void renderer_init(id<MTLDevice> dev);
id<MTLCommandQueue> renderer_queue(void);
id<MTLTexture> renderer_texture(NvnTexture *t, id<MTLBlitCommandEncoder> blit, bool for_render);
MTLPixelFormat renderer_pixel_format(uint32_t nvn_format);
bool renderer_format_alpha_one(uint32_t nvn_format);
extern id<MTLBuffer> g_guest_buffer;
extern uint64_t g_guest_buffer_base;
// Shader global memory on Metal (rt.h GMEM_*): the table of wrapped chunks, bound at GMEM_BUFFER_INDEX with the
// chunks made resident. gmem_sync wraps chunks the kernel mapped memory in since the last call (render thread).
void gmem_sync(void);
void gmem_bind_render(id<MTLRenderCommandEncoder> enc, bool vertex, bool fragment);
void gmem_bind_compute(id<MTLComputeCommandEncoder> ce);
id<MTLBuffer> gmem_buffer_at(uint64_t addr, uint64_t size, uint64_t *off);  // (nil: not wrapped)
void gmem_bind_xfb(id<MTLRenderCommandEncoder> enc, const uint64_t *addr, const uint64_t *size);  // (addr NULL: off)
#endif
#include <SDL3/SDL_events.h>

bool renderer_is_gpu_owned(NvnTexture *t);
void renderer_flush(void);  // finish all recorded GPU work
bool renderer_origin_lower_left(void);
const char *renderer_stats(void);
bool renderer_format_is_depth(uint32_t f);
bool renderer_format_has_stencil(uint32_t f);
void renderer_mark_gpu_owned(NvnTexture *t);
void input_handle_event(const SDL_Event *e);
void input_rumble_poll(void);
void input_rumble_stop(void);
void input_led_poll(void);  // controller light: UI thread, after input_rumble_poll
void input_led_stop(void);
bool input_user_blocked(const SDL_Event *e);
struct SDL_Window;
void input_mouse_update(struct SDL_Window *w);  // after each batch of events: the mouse camera holds the cursor or not
void input_cursor_event(const SDL_Event *e);  // hide the mouse cursor on pad / key play, show it on mouse use
// g_settings.bg_input -> SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS (before SDL_Init, and again when the setting
// changes: SDL reads the hint live)
void input_apply_background(void);
void input_load_user_mappings(void);  // after SDL_Init: the data root's gamecontrollerdb.txt, if there is one
