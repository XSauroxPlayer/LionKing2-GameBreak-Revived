/* Our own DirectDraw for The Lion King II: Simba's Pride GameBreak! (Disney Interactive, 1999): 2D only, shared
   types. The game uses IDirectDraw2 with an 8-bit 640x480 mode and IDirectDrawSurface2/3. */
#pragma once
#define CINTERFACE
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include "log.h"

/* Every COM interface of ours is a pointer to a vtable stored at the start of a field of the object. */
typedef struct { const void *const *vtbl; } Iface;
#define CONTAINER(ptr, type, field) ((type *)((BYTE *)(ptr) - offsetof(type, field)))

/* A method we do not implement: logs its name once and fails. N is the number of arguments after `this`. */
void dd_unimplemented(const char *name);
#define UNIMPL1(fn) static HRESULT WINAPI fn(void *s, void *a) { dd_unimplemented(#fn); return E_NOTIMPL; }
#define UNIMPL2(fn) static HRESULT WINAPI fn(void *s, void *a, void *b) { dd_unimplemented(#fn); return E_NOTIMPL; }
#define UNIMPL3(fn) static HRESULT WINAPI fn(void *s, void *a, void *b, void *c) { dd_unimplemented(#fn); return E_NOTIMPL; }
#define UNIMPL4(fn) static HRESULT WINAPI fn(void *s, void *a, void *b, void *c, void *d) { dd_unimplemented(#fn); return E_NOTIMPL; }
#define UNIMPL5(fn) static HRESULT WINAPI fn(void *s, void *a, void *b, void *c, void *d, void *e) { dd_unimplemented(#fn); return E_NOTIMPL; }

typedef struct DDraw DDraw;
typedef struct Surface Surface;

typedef struct Palette {
    Iface iface;
    LONG ref;
    PALETTEENTRY entries[256];
} Palette;

typedef struct Clipper {
    Iface iface;
    LONG ref;
    HWND hwnd;
} Clipper;

/* IDirectDraw, IDirectDraw2 and IDirectDraw4/7 share the object; the display is virtual: the mode the game sets is
   the size of the picture that present.c scales into its window. */
struct DDraw {
    Iface dd1, dd2, dd7;
    LONG ref;
    HWND hwnd;
    int width, height, bpp;     /* the display mode the game set (0 = none yet) */
    Surface *primary;
};

/* Pixels live in a DIB section, so GetDC works on every surface. A flipping chain swaps them on Flip. */
typedef struct {
    BYTE *bits;
    HBITMAP dib;
    HDC dc;
    HGDIOBJ old_bmp;
} Buffer;

struct Surface {
    Iface dds;                  /* IDirectDrawSurface 1, 2 and 3: one vtable */
    Iface dds7;                 /* IDirectDrawSurface7 */
    LONG ref;
    DDraw *dd;
    DWORD caps;
    int w, h, pitch, bpp;
    DDPIXELFORMAT pf;
    Buffer buf;
    Surface *back;              /* flipping chain: primary -> back buffer */
    Surface *chain_owner;       /* back buffer: the primary that owns it */
    Palette *pal;
    Clipper *clipper;
    DWORD ck_flags;             /* DDCKEY_SRCBLT / DDCKEY_DESTBLT that are set */
    DDCOLORKEY ck_src, ck_dst;
    RECT locked;                /* the rect of the current Lock (the whole surface without one) */
};

/* activity of the game, logged every 2 s by present.c (log level 2) */
extern volatile LONG g_stat_blts, g_stat_locks, g_stat_dcs, g_stat_flips;
extern volatile LONGLONG g_stat_blt_px, g_stat_ticks; /* pixels written by Blt; QPC ticks spent in Blt */
LONGLONG qpc(void);

extern DDraw *g_dd;              /* the DirectDraw object the game uses */
HRESULT ddraw_create(DDraw **out);
Surface *surface_from(void *iface); /* NULL if not one of ours */
/* sd is a DDSURFACEDESC or a DDSURFACEDESC2: the fields read are at the same offsets */
HRESULT surface_create(DDraw *dd, const DDSURFACEDESC2 *sd, Surface **out);
void surface_addref(Surface *s);
void surface_release(Surface *s);
Palette *palette_from(void *iface);
HRESULT palette_create(DWORD flags, const PALETTEENTRY *entries, Palette **out);
void palette_release(Palette *p);
HRESULT clipper_create(Clipper **out);
void clipper_release(Clipper *c);
const char *fmt_sd(const DDSURFACEDESC2 *sd);

/* present.c: the virtual screen shown scaled in the game window, and the mouse mapped back */
void present_config(const char *ini);
void present_set_mode(HWND hwnd, int w, int h);
void present_frame(Surface *front, const RECT *changed); /* the primary surface changed (NULL: all of it) */
void present_commit(void);              /* the frame is complete: the game waits for the vertical blank */
void present_forget(Surface *s);        /* s is being destroyed */
void present_install_hooks(HMODULE mod); /* user32 imports of one game module */
/* surface.c: waits until 1/60 s after the last call (a steady 60 Hz whatever the real screen does) */
void pace_frames(void);

/* Replaces the address of an imported function in mod's import table; *orig gets the old one (if still NULL). */
void hook_iat(HMODULE mod, const char *dll, const char *fn, void *repl, void **orig);
void hook_iat_ordinal(HMODULE mod, const char *dll, WORD ordinal, void *repl, void **orig);

/* registry.c: the game's keys under HKLM\Software\Disney Interactive kept in the ini instead */
void registry_install_hooks(HMODULE mod, const char *dir, const char *ini);
/* input.c: the DirectInput keyboard (tests: scripted keys), the joystick */
void input_install_hooks(HMODULE mod);
BOOL input_test_key(BYTE dik);          /* tests: the scripted key (DIK_ code) is down now */
/* tests: LK2_TEST_INPUT=1 (never activate the window, scripted input), LK2_MUTE=1 (no sound) */
BOOL test_input(void);
BOOL test_muted(void);
