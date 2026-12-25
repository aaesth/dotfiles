/* dwm config — colors come from pywal via Xresources (dwm.*), reload: xsetroot -name dwm:reload */

/* appearance */
static const unsigned int borderpx  = 2;        /* square border, no rounding anywhere */
static const unsigned int snap      = 16;
static const int gappx_default      = 10;       /* gaps between windows (super+g toggles) */
static const int showbar            = 1;
static const int topbar             = 1;
static const int user_bh            = 34;       /* bar height */
static const char *fonts[]          = { "Inter:style=Medium:size=10.5", "Symbols Nerd Font:size=11" };

/* fallback colors; overwritten at startup/reload from Xresources (dwm.*) */
static char normbg[]     = "#1c1c1c";
static char normfg[]     = "#7a7a7a";
static char normborder[] = "#2e2e2e";
static char selbg[]      = "#1c1c1c";
static char selfg[]      = "#e0e0e0";
static char selborder[]  = "#8c8c8c";
static char titlefg[]    = "#bdbdbd";

static const char *colors[][3]      = {
	/*                fg       bg      border   */
	[SchemeNorm]  = { normfg,  normbg, normborder },
	[SchemeSel]   = { selfg,   selbg,  selborder },
	[SchemeTitle] = { titlefg, normbg, selborder },
};

static const struct { const char *name; char *dst; } xrdbcolors[] = {
	{ "normbg", normbg }, { "normfg", normfg }, { "normborder", normborder },
	{ "selbg", selbg },   { "selfg", selfg },   { "selborder", selborder },
	{ "titlefg", titlefg },
};

/* windows dwm never manages (just mapped on top) */
static const char *unmanaged[] = { "eww" };
/* where eww popups appear (matched on window title "Eww - <name>"): 0 top-right, 1 center, 2 top-center */
static const struct { const char *title; int place; } popupplace[] = {
	{ "Eww - power", 1 },
};

/* tagging */
static const char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };

static const Rule rules[] = {
	/* class              instance    title       tags mask     isfloating   monitor */
	{ "Pavucontrol",      NULL,       NULL,       0,            1,           -1 },
	{ "pavucontrol",      NULL,       NULL,       0,            1,           -1 },
	{ "Nsxiv",            NULL,       NULL,       0,            1,           -1 },
	{ "mpv",              NULL,       NULL,       0,            1,           -1 },
	{ "Xarchiver",        NULL,       NULL,       0,            1,           -1 },
	{ "Thunar",           NULL,  "File Operation Progress", 0,  1,           -1 },
	{ "Polkit-gnome-authentication-agent-1", NULL, NULL, 0,     1,           -1 },
	{ NULL,               NULL,       "Picture-in-Picture", 0,  1,           -1 },
	{ "Xephyr",           NULL,       NULL,       0,            1,           -1 },
};

/* layout(s) */
static const float mfact     = 0.55;
static const int nmaster     = 1;
static const int resizehints = 0;    /* 0: no odd gaps from terminal size hints */
static const int lockfullscreen = 1;
static const int refreshrate = 1000; /* window moves: every pointer update (cheap) */
static const int resizerate  = 120;  /* resizes/sec: apps must re-layout+redraw each one */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "::",       dwindle }, /* first entry is default: Hyprland-style */
	{ "[]=",      tile },    /* old master/stack */
	{ "><>",      NULL },    /* floating */
	{ "[ ]",      monocle },
};

/* key definitions — Super */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* scratchpads: toggled overlays (floating, centered, hidden when toggled off) */
static const char *sp_spotify[] = { "flatpak", "run", "com.spotify.Client", "--enable-smooth-scrolling", "--remote-debugging-port=9224", NULL };
static const char *sp_discord[] = { "sh", "-c",
	"exec \"$HOME/vesktop.AppImage\" --no-sandbox --remote-debugging-port=9223 --enable-smooth-scrolling", NULL };
static const Scratchpad scratchpads[] = {
	/* class       launch command */
	{ "spotify",   sp_spotify },
	{ "vesktop",   sp_discord },
};

/* commands */
static char dmenumon[2] = "0";
static const char *dmenucmd[] = { "launcher", "-m", dmenumon, NULL };
static const char *termcmd[]  = { "alacritty", NULL };
static const char *filecmd[]  = { "thunar", NULL };
static const char *panelcmd[] = { "panel-toggle", NULL };

#include <X11/XF86keysym.h>

static const Key keys[] = {
	/* modifier                     key        function        argument */
	{ MODKEY,                       XK_a,      spawn,          {.v = dmenucmd } },
	{ MODKEY,                       XK_w,      spawn,          SHCMD("popup aether") },
	{ MODKEY,                       XK_t,      spawn,          {.v = termcmd } },
	{ MODKEY,                       XK_e,      spawn,          {.v = filecmd } },
	{ MODKEY,                       XK_s,      togglescratch,  {.ui = 0 } },  /* Spotify overlay */
	{ MODKEY,                       XK_d,      togglescratch,  {.ui = 1 } },  /* Discord overlay */
	{ MODKEY,                       XK_n,      spawn,          {.v = panelcmd } },
	{ MODKEY,                       XK_p,      spawn,          SHCMD("popup media") },
	{ MODKEY,                       XK_i,      spawn,          SHCMD("popup sysmon") },
	{ MODKEY,                       XK_Escape, spawn,          SHCMD("popup power") },
	{ MODKEY|ShiftMask,             XK_w,      spawn,          SHCMD("wall-pick") },
	{ MODKEY|ShiftMask,             XK_s,      spawn,          SHCMD("shot region") },
	{ 0,                            XK_Print,  spawn,          SHCMD("shot full") },
	{ ControlMask,                  XK_Print,  spawn,          SHCMD("shot region") },
	{ Mod1Mask,                     XK_Print,  spawn,          SHCMD("shot window") },
	{ 0, XF86XK_AudioRaiseVolume,              spawn,          SHCMD("vol up") },
	{ 0, XF86XK_AudioLowerVolume,              spawn,          SHCMD("vol down") },
	{ 0, XF86XK_AudioMute,                     spawn,          SHCMD("vol mute") },
	{ 0, XF86XK_AudioPlay,                     spawn,          SHCMD("playerctl play-pause") },
	{ 0, XF86XK_AudioNext,                     spawn,          SHCMD("playerctl next") },
	{ 0, XF86XK_AudioPrev,                     spawn,          SHCMD("playerctl previous") },
	{ MODKEY,                       XK_b,      togglebar,      {0} },
	/* Hyprland-style directional focus / swap (arrows or hjkl) */
	{ MODKEY,                       XK_h,      focusdir,       {.i = 0 } },
	{ MODKEY,                       XK_l,      focusdir,       {.i = 1 } },
	{ MODKEY,                       XK_k,      focusdir,       {.i = 2 } },
	{ MODKEY,                       XK_j,      focusdir,       {.i = 3 } },
	{ MODKEY,                       XK_Left,   focusdir,       {.i = 0 } },
	{ MODKEY,                       XK_Right,  focusdir,       {.i = 1 } },
	{ MODKEY,                       XK_Up,     focusdir,       {.i = 2 } },
	{ MODKEY,                       XK_Down,   focusdir,       {.i = 3 } },
	{ MODKEY|ShiftMask,             XK_h,      swapdir,        {.i = 0 } },
	{ MODKEY|ShiftMask,             XK_l,      swapdir,        {.i = 1 } },
	{ MODKEY|ShiftMask,             XK_k,      swapdir,        {.i = 2 } },
	{ MODKEY|ShiftMask,             XK_j,      swapdir,        {.i = 3 } },
	{ MODKEY|ShiftMask,             XK_Left,   swapdir,        {.i = 0 } },
	{ MODKEY|ShiftMask,             XK_Right,  swapdir,        {.i = 1 } },
	{ MODKEY|ShiftMask,             XK_Up,     swapdir,        {.i = 2 } },
	{ MODKEY|ShiftMask,             XK_Down,   swapdir,        {.i = 3 } },
	{ MODKEY,                       XK_Tab,    view,           {0} },
	{ MODKEY,                       XK_c,      killclient,     {0} },
	{ MODKEY|ShiftMask,             XK_t,      setlayout,      {.v = &layouts[0]} },
	{ MODKEY|ShiftMask,             XK_m,      setlayout,      {.v = &layouts[1]} },
	{ MODKEY|ShiftMask,             XK_f,      setlayout,      {.v = &layouts[2]} },
	{ MODKEY,                       XK_m,      setlayout,      {.v = &layouts[3]} },
	{ MODKEY,                       XK_f,      togglefullscr,  {0} },
	{ MODKEY|ShiftMask,             XK_space,  togglefloating, {0} },
	{ MODKEY,                       XK_g,      togglegaps,     {0} },
	{ MODKEY,                       XK_equal,  resetfacts,     {0} },
	{ MODKEY|ShiftMask,             XK_r,      xrdb,           {0} },
	{ MODKEY,                       XK_0,      view,           {.ui = ~0 } },
	{ MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } },
	{ MODKEY,                       XK_comma,  focusmon,       {.i = -1 } },
	{ MODKEY,                       XK_period, focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1 } },
	TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	TAGKEYS(                        XK_7,                      6)
	TAGKEYS(                        XK_8,                      7)
	TAGKEYS(                        XK_9,                      8)
	{ MODKEY|ShiftMask,             XK_q,      quit,           {0} },
};

/* button definitions */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[3]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button1,        statusclick,    {.i = 1 } },
	{ ClkStatusText,        0,              Button2,        statusclick,    {.i = 2 } },
	{ ClkStatusText,        0,              Button3,        statusclick,    {.i = 3 } },
	{ ClkStatusText,        0,              Button4,        statusclick,    {.i = 4 } },
	{ ClkStatusText,        0,              Button5,        statusclick,    {.i = 5 } },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};
