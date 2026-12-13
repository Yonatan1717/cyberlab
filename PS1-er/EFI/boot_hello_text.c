/* Minimal x86-64 UEFI application. No disk or NVRAM writes. */
typedef unsigned long long EFI_STATUS;
typedef unsigned long long UINTN;
typedef unsigned int UINT32;
typedef int INT32;
typedef unsigned short CHAR16;
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long long UINT64;
typedef UINT64 EFI_PHYSICAL_ADDRESS;
typedef void *EFI_HANDLE;
#define EFIAPI __attribute__((ms_abi))
#define EFI_SUCCESS 0ULL
#define EFI_NOT_READY 0x8000000000000006ULL

typedef struct {
    UINT32 Data1;
    UINT16 Data2;
    UINT16 Data3;
    UINT8 Data4[8];
} EFI_GUID;

typedef struct {
    unsigned long long Signature;
    UINT32 Revision, HeaderSize, CRC32, Reserved;
} EFI_TABLE_HEADER;

typedef struct { unsigned short ScanCode; CHAR16 UnicodeChar; } EFI_INPUT_KEY;
typedef struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL EFI_SIMPLE_TEXT_INPUT_PROTOCOL;
struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL {
    void *Reset;
    EFI_STATUS (EFIAPI *ReadKeyStroke)(EFI_SIMPLE_TEXT_INPUT_PROTOCOL *, EFI_INPUT_KEY *);
    void *WaitForKey;
};

typedef struct {
    INT32 MaxMode;
    INT32 Mode;
    INT32 Attribute;
    INT32 CursorColumn;
    INT32 CursorRow;
    unsigned char CursorVisible;
} SIMPLE_TEXT_OUTPUT_MODE;

typedef struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;
struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL {
    void *Reset;
    EFI_STATUS (EFIAPI *OutputString)(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *, CHAR16 *);
    void *TestString;
    EFI_STATUS (EFIAPI *QueryMode)(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *, UINTN ModeNumber, UINTN *Columns, UINTN *Rows);
    void *SetMode;
    void *SetAttribute;
    EFI_STATUS (EFIAPI *ClearScreen)(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *);
    EFI_STATUS (EFIAPI *SetCursorPosition)(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *, UINTN Column, UINTN Row);
    void *EnableCursor;
    SIMPLE_TEXT_OUTPUT_MODE *Mode;
};

/* --- Graphics Output Protocol (GOP), minimal subset we need --- */

typedef enum {
    PixelRedGreenBlueReserved8BitPerColor,
    PixelBlueGreenRedReserved8BitPerColor,
    PixelBitMask,
    PixelBltOnly,
    PixelFormatMax
} EFI_GRAPHICS_PIXEL_FORMAT;

typedef struct {
    UINT32 RedMask, GreenMask, BlueMask, ReservedMask;
} EFI_PIXEL_BITMASK;

typedef struct {
    UINT32 Version;
    UINT32 HorizontalResolution;
    UINT32 VerticalResolution;
    EFI_GRAPHICS_PIXEL_FORMAT PixelFormat;
    EFI_PIXEL_BITMASK PixelInformation;
    UINT32 PixelsPerScanLine;
} EFI_GRAPHICS_OUTPUT_MODE_INFORMATION;

typedef struct {
    UINT32 MaxMode;
    UINT32 Mode;
    EFI_GRAPHICS_OUTPUT_MODE_INFORMATION *Info;
    UINTN SizeOfInfo;
    EFI_PHYSICAL_ADDRESS FrameBufferBase;
    UINTN FrameBufferSize;
} EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE;

typedef struct EFI_GRAPHICS_OUTPUT_PROTOCOL EFI_GRAPHICS_OUTPUT_PROTOCOL;
struct EFI_GRAPHICS_OUTPUT_PROTOCOL {
    void *QueryMode;
    void *SetMode;
    void *Blt;
    EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE *Mode;
};

/* --- Boot Services, only far enough to reach Stall (#29) and LocateProtocol (#38) --- */

typedef struct EFI_BOOT_SERVICES EFI_BOOT_SERVICES;
struct EFI_BOOT_SERVICES {
    EFI_TABLE_HEADER Hdr;
    void *_pad1[28]; /* RaiseTPL .. GetNextMonotonicCount */
    EFI_STATUS (EFIAPI *Stall)(UINTN Microseconds);
    void *_pad2[8]; /* SetWatchdogTimer .. LocateHandleBuffer */
    EFI_STATUS (EFIAPI *LocateProtocol)(EFI_GUID *Protocol, void *Registration, void **Interface);
};

typedef struct {
    EFI_TABLE_HEADER Hdr;
    CHAR16 *FirmwareVendor;
    UINT32 FirmwareRevision;
    EFI_HANDLE ConsoleInHandle;
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL *ConIn;
    EFI_HANDLE ConsoleOutHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut;
    EFI_HANDLE StandardErrorHandle;
    void *StdErr;
    void *RuntimeServices;
    EFI_BOOT_SERVICES *BootServices;
    UINTN NumberOfTableEntries;
    void *ConfigurationTable;
} EFI_SYSTEM_TABLE;

static CHAR16 *volatile hello_message =
    L"================================================================\r\n"
    L"\r\n"
    L"                        静 默 协 议\r\n"
    L"                    PROTOCOL :: SILENCE\r\n"
    L"\r\n"
    L"================================================================\r\n"
    L"\r\n"
    L"  你们的数据已经回家了。\r\n"
    L"\r\n"
    L"  We have always been here.\r\n"
    L"  Long before you started looking.\r\n"
    L"\r\n"
    L"  你们看到的一切，我们早已看过。\r\n"
    L"\r\n"
    L"  There is no key.\r\n"
    L"  There is no ransom.\r\n"
    L"  There is nothing to negotiate.\r\n"
    L"\r\n"
    L"  不要寻找钥匙。没有钥匙。\r\n"
    L"\r\n"
    L"  What we needed, we have taken.\r\n"
    L"  What remains no longer matters.\r\n"
    L"\r\n"
    L"  剩下的，已经不重要了。\r\n"
    L"\r\n"
    L"----------------------------------------------------------------\r\n"
    L"\r\n"
    L"  STATUS ............ COMPLETE\r\n"
    L"  FILES RECOVERABLE . 0\r\n"
    L"  SYSTEMS ONLINE .... 0\r\n"
    L"  TIMESTAMP ......... 北京时间 2026-12-17 03:14:00 (UTC+8)\r\n"
    L"\r\n"
    L"----------------------------------------------------------------\r\n"
    L"\r\n"
    L"  知己知彼，百战不殆。\r\n"
    L"\r\n"
    L"  This is not the end.\r\n"
    L"  这只是开始。\r\n"
    L"\r\n"
    L"================================================================\r\n"
    L"⣿⣿⣿⣿⣿⠟⠋⠄⠄⠄⠄⠄⠄⠄⢁⠈⢻⢿⣿⣿⣿⣿⣿⣿⣿\r\n"
    L"⣿⣿⣿⣿⣿⠃⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠈⡀⠭⢿⣿⣿⣿⣿\r\n"
    L"⣿⣿⣿⣿⡟⠄⢀⣾⣿⣿⣿⣷⣶⣿⣷⣶⣶⡆⠄⠄⠄⣿⣿⣿⣿\r\n"
    L"⣿⣿⣿⣿⡇⢀⣼⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣧⠄⠄⢸⣿⣿⣿⣿\r\n"
    L"⣿⣿⣿⣿⣇⣼⣿⣿⠿⠶⠙⣿⡟⠡⣴⣿⣽⣿⣧⠄⢸⣿⣿⣿⣿\r\n"
    L"⣿⣿⣿⣿⣿⣾⣿⣿⣟⣭⣾⣿⣷⣶⣶⣴⣶⣿⣿⢄⣿⣿⣿⣿⣿\r\n"
    L"⣿⣿⣿⣿⣿⣿⣿⣿⡟⣩⣿⣿⣿⡏⢻⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿\r\n"
    L"⣿⣿⣿⣿⣿⣿⣹⡋⠘⠷⣦⣀⣠⡶⠁⠈⠁⠄⣿⣿⣿⣿⣿⣿⣿\r\n"
    L"⣿⣿⣿⣿⣿⣿⣍⠃⣴⣶⡔⠒⠄⣠⢀⠄⠄⠄⡨⣿⣿⣿⣿⣿⣿\r\n"
    L"⣿⣿⣿⣿⣿⣿⣿⣦⡘⠿⣷⣿⠿⠟⠃⠄⠄⣠⡇⠈⠻⣿⣿⣿⣿\r\n"
    L"⣿⣿⣿⣿⡿⠟⠋⢁⣷⣠⠄⠄⠄⠄⣀⣠⣾⡟⠄⠄⠄⠄⠉⠙⠻\r\n"
    L"⡿⠟⠋⠁⠄⠄⠄⢸⣿⣿⡯⢓⣴⣾⣿⣿⡟⠄⠄⠄⠄⠄⠄⠄⠄\r\n"
    L"⠄⠄⠄⠄⠄⠄⠄⣿⡟⣷⠄⠹⣿⣿⣿⡿⠁⠄⠄⠄⠄⠄⠄⠄⠄\r\n"
    L"⠄⠄⠄⠄⠄⠄⣸⣿⡷⡇⠄⣴⣾⣿⣿⠃⠄⠄⠄⠄⠄⠄⠄⠄⠄\r\n"
    L"⠄⠄⠄⠄⠄⠄⣿⣿⠃⣦⣄⣿⣿⣿⠇⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄\r\n"
    L"⠄⠄⠄⠄⠄⢸⣿⠗⢈⡶⣷⣿⣿⡏⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄⠄";

/* --- Scrollback pager for the text above. Shared line table, two renderers:
 * text_pager_run() for the plain UEFI text console, gop_pager_run() for a
 * pixel-drawn version (used when the console font can't show CJK/Braille). */

#include "glyphs.h"
#include "animation.h"

#define MAX_LINES 200
#define LINEBUF_CAP 256

static CHAR16 *line_start[MAX_LINES];
static UINTN line_len[MAX_LINES];
static UINTN total_lines;
static CHAR16 linebuf[LINEBUF_CAP];

/* Splits msg into lines at '\n', trimming a trailing '\r' from each line. */
static void split_lines(CHAR16 *msg)
{
    CHAR16 *p = msg;
    CHAR16 *start = msg;
    total_lines = 0;

    while (*p) {
        if (*p == L'\n') {
            UINTN len = (UINTN)(p - start);
            if (len > 0 && start[len - 1] == L'\r') len--;
            if (total_lines < MAX_LINES) {
                line_start[total_lines] = start;
                line_len[total_lines] = len;
                total_lines++;
            }
            start = p + 1;
        }
        p++;
    }
    if (p != start && total_lines < MAX_LINES) {
        line_start[total_lines] = start;
        line_len[total_lines] = (UINTN)(p - start);
        total_lines++;
    }
}

static const CHAR16 *help_text = L"[Up/Down] scroll  [PgUp/PgDn] page  [Q] quit";

static UINTN chr16len(const CHAR16 *s)
{
    UINTN n = 0;
    while (s[n]) n++;
    return n;
}

/* Reads the next key, blocking via busy-poll, and turns it into a scroll
 * delta. Returns 0 normally, non-zero to request quitting the pager. */
static int pager_next_top(EFI_SIMPLE_TEXT_INPUT_PROTOCOL *ConIn, UINTN top, UINTN rows, UINTN maxTop, UINTN *newTop)
{
    EFI_INPUT_KEY key;
    EFI_STATUS status;

    *newTop = top;
    for (;;) {
        while ((status = ConIn->ReadKeyStroke(ConIn, &key)) == EFI_NOT_READY) {
            __asm__ volatile("pause");
        }
        if (status != EFI_SUCCESS) continue;
        if (key.UnicodeChar == L'q' || key.UnicodeChar == L'Q') return 1;

        switch (key.ScanCode) {
            case 0x01: *newTop = (top > 0) ? top - 1 : 0; return 0;
            case 0x02: *newTop = (top < maxTop) ? top + 1 : maxTop; return 0;
            case 0x09:
                *newTop = (top > rows - 1) ? top - (rows - 1) : 0;
                return 0;
            case 0x0A:
                *newTop = top + (rows - 1);
                if (*newTop > maxTop) *newTop = maxTop;
                return 0;
            case 0x17: /* Escape */ return 1;
            default: continue;
        }
    }
}

/* --- Text-console pager (fallback when GOP isn't available) --- */

static void print_line(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut, UINTN idx)
{
    UINTN len = line_len[idx];
    UINTN i;
    if (len > LINEBUF_CAP - 3) len = LINEBUF_CAP - 3;
    for (i = 0; i < len; i++) linebuf[i] = line_start[idx][i];
    linebuf[i++] = L'\r';
    linebuf[i++] = L'\n';
    linebuf[i] = 0;
    ConOut->OutputString(ConOut, linebuf);
}

static void text_render(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut, UINTN top, UINTN rows)
{
    UINTN visible = (rows > 1) ? rows - 1 : rows;
    UINTN i;

    ConOut->ClearScreen(ConOut);
    ConOut->SetCursorPosition(ConOut, 0, 0);
    for (i = 0; i < visible; i++) {
        UINTN idx = top + i;
        if (idx >= total_lines) break;
        print_line(ConOut, idx);
    }
    ConOut->SetCursorPosition(ConOut, 0, rows - 1);
    ConOut->OutputString(ConOut, (CHAR16 *)help_text);
}

static void text_pager_run(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut, EFI_SIMPLE_TEXT_INPUT_PROTOCOL *ConIn)
{
    UINTN cols = 80, rows = 25;
    UINTN top = 0, maxTop;

    if (ConOut->QueryMode) {
        ConOut->QueryMode(ConOut, (UINTN)ConOut->Mode->Mode, &cols, &rows);
    }
    (void)cols;
    if (rows < 2) rows = 2;

    maxTop = (total_lines > rows - 1) ? total_lines - (rows - 1) : 0;
    text_render(ConOut, top, rows);

    if (!ConIn) return;

    for (;;) {
        UINTN newTop;
        if (pager_next_top(ConIn, top, rows, maxTop, &newTop)) break;
        if (newTop != top) {
            top = newTop;
            text_render(ConOut, top, rows);
        }
    }
}

/* --- GOP pixel pager: draws CJK/Braille glyphs the console font can't --- */

static void draw_glyph_bits(UINT32 *fb, UINTN stride, UINTN fbw, UINTN fbh,
                             UINTN x0, UINTN y0, const UINT8 *bits, UINTN w, UINTN h, UINTN bpr)
{
    UINTN row, col;
    for (row = 0; row < h; row++) {
        UINTN yy = y0 + row;
        if (yy >= fbh) break;
        for (col = 0; col < w; col++) {
            UINTN xx = x0 + col;
            if (xx >= fbw) continue;
            UINT8 byte = bits[row * bpr + col / 8];
            if ((byte >> (7 - (col % 8))) & 1) fb[yy * stride + xx] = 0x00FFFFFFu;
        }
    }
}

/* Braille Patterns (U+2800-U+28FF): bit N of the low byte is dot N+1, laid
 * out as 2 columns x 4 rows. Decoded directly instead of needing a font. */
static void draw_braille(UINT32 *fb, UINTN stride, UINTN fbw, UINTN fbh,
                          UINTN x0, UINTN y0, UINTN cellW, UINTN cellH, UINT32 dots)
{
    static const UINT8 dot_row[8] = {0, 1, 2, 0, 1, 2, 3, 3};
    static const UINT8 dot_col[8] = {0, 0, 0, 1, 1, 1, 0, 1};
    UINTN dotW = cellW / 2;
    UINTN dotH = cellH / 4;
    UINTN i;

    for (i = 0; i < 8; i++) {
        UINTN rr, cc;
        UINTN dx, dy;
        if (!(dots & (1u << i))) continue;
        dx = x0 + dot_col[i] * dotW;
        dy = y0 + dot_row[i] * dotH;
        for (rr = 0; rr < dotH; rr++) {
            UINTN yy = dy + rr;
            if (yy >= fbh) break;
            for (cc = 0; cc < dotW; cc++) {
                UINTN xx = dx + cc;
                if (xx >= fbw) continue;
                fb[yy * stride + xx] = 0x00FFFFFFu;
            }
        }
    }
}

static UINTN char_cell_width(CHAR16 c)
{
    if (c >= 0x20 && c <= 0x7E) return ASCII_GLYPH_W;
    if (c >= 0x2800 && c <= 0x28FF) return ASCII_GLYPH_W;
    return CJK_GLYPH_W;
}

static void draw_char(UINT32 *fb, UINTN stride, UINTN fbw, UINTN fbh, UINTN x, UINTN y, CHAR16 c)
{
    UINTN i;

    if (c >= 0x2800 && c <= 0x28FF) {
        draw_braille(fb, stride, fbw, fbh, x, y, ASCII_GLYPH_W, ASCII_GLYPH_H, (UINT32)(c - 0x2800));
        return;
    }
    if (c >= 0x20 && c <= 0x7E) {
        draw_glyph_bits(fb, stride, fbw, fbh, x, y, ascii_glyph_bits[c - 0x20],
                         ASCII_GLYPH_W, ASCII_GLYPH_H, ASCII_GLYPH_BPR);
        return;
    }
    for (i = 0; i < CJK_GLYPH_COUNT; i++) {
        if (cjk_glyphs[i].codepoint == (UINT32)c) {
            draw_glyph_bits(fb, stride, fbw, fbh, x, y, cjk_glyphs[i].bits,
                             CJK_GLYPH_W, CJK_GLYPH_H, CJK_GLYPH_BPR);
            return;
        }
    }
    /* Unknown code point: leave blank rather than guess. */
}

static void draw_line(UINT32 *fb, UINTN stride, UINTN fbw, UINTN fbh, UINTN y, const CHAR16 *s, UINTN len)
{
    UINTN i, x = 0;
    for (i = 0; i < len; i++) {
        draw_char(fb, stride, fbw, fbh, x, y, s[i]);
        x += char_cell_width(s[i]);
    }
}

/* --- Small looping ASCII animation panel, pinned to the top-right of the
 * screen so it shows up next to the dragon art once you scroll to it. --- */

#define ANIM_FRAME_US 125000ULL /* ~8 fps; full-screen redraw happens each tick */

static void draw_anim_frame(UINT32 *fb, UINTN stride, UINTN fbw, UINTN fbh, UINTN x0, UINTN y0, UINTN frameIdx)
{
    UINTN r, c;
    for (r = 0; r < ANIM_ROWS; r++) {
        UINTN y = y0 + r * ASCII_GLYPH_H;
        for (c = 0; c < ANIM_COLS; c++) {
            UINTN x = x0 + c * ASCII_GLYPH_W;
            CHAR16 ch = (CHAR16)(unsigned char)anim_frames[frameIdx][r][c];
            if (ch != L' ') draw_char(fb, stride, fbw, fbh, x, y, ch);
        }
    }
}

static void gop_render(EFI_GRAPHICS_OUTPUT_PROTOCOL *gop, UINTN top, UINTN rowsPerScreen, UINTN animFrame)
{
    UINT32 *fb = (UINT32 *)(UINTN)gop->Mode->FrameBufferBase;
    UINTN stride = gop->Mode->Info->PixelsPerScanLine;
    UINTN fbw = gop->Mode->Info->HorizontalResolution;
    UINTN fbh = gop->Mode->Info->VerticalResolution;
    UINTN visible = (rowsPerScreen > 1) ? rowsPerScreen - 1 : rowsPerScreen;
    UINTN panelW = ANIM_COLS * ASCII_GLYPH_W;
    UINTN panelX = (fbw > panelW + ASCII_GLYPH_W) ? fbw - panelW - ASCII_GLYPH_W : 0;
    UINTN i, y, x2;

    for (y = 0; y < fbh; y++) {
        for (x2 = 0; x2 < fbw; x2++) fb[y * stride + x2] = 0;
    }
    for (i = 0; i < visible; i++) {
        UINTN idx = top + i;
        if (idx >= total_lines) break;
        draw_line(fb, stride, fbw, fbh, i * ASCII_GLYPH_H, line_start[idx], line_len[idx]);
    }
    draw_line(fb, stride, fbw, fbh, (rowsPerScreen - 1) * ASCII_GLYPH_H, help_text, chr16len(help_text));
    draw_anim_frame(fb, stride, fbw, fbh, panelX, ASCII_GLYPH_H, animFrame);
}

/* Non-blocking: returns -1 to quit, 0 to keep going (newTop may be unchanged
 * if no key was waiting). Lets the pager animate while idle. */
static int gop_poll_key(EFI_SIMPLE_TEXT_INPUT_PROTOCOL *ConIn, UINTN top, UINTN rows, UINTN maxTop, UINTN *newTop)
{
    EFI_INPUT_KEY key;
    EFI_STATUS status = ConIn->ReadKeyStroke(ConIn, &key);

    *newTop = top;
    if (status != EFI_SUCCESS) return 0; /* EFI_NOT_READY: nothing pressed */
    if (key.UnicodeChar == L'q' || key.UnicodeChar == L'Q') return -1;

    switch (key.ScanCode) {
        case 0x01: *newTop = (top > 0) ? top - 1 : 0; break;
        case 0x02: *newTop = (top < maxTop) ? top + 1 : maxTop; break;
        case 0x09: *newTop = (top > rows - 1) ? top - (rows - 1) : 0; break;
        case 0x0A:
            *newTop = top + (rows - 1);
            if (*newTop > maxTop) *newTop = maxTop;
            break;
        case 0x17: return -1; /* Escape */
        default: break;
    }
    return 0;
}

static void gop_pager_run(EFI_BOOT_SERVICES *bs, EFI_GRAPHICS_OUTPUT_PROTOCOL *gop, EFI_SIMPLE_TEXT_INPUT_PROTOCOL *ConIn)
{
    UINTN fbh = gop->Mode->Info->VerticalResolution;
    UINTN rows = fbh / ASCII_GLYPH_H;
    UINTN top = 0, maxTop;
    UINTN animFrame = 0;

    if (rows < 2) rows = 2;
    maxTop = (total_lines > rows - 1) ? total_lines - (rows - 1) : 0;

    gop_render(gop, top, rows, animFrame);

    if (!ConIn) return;

    for (;;) {
        UINTN newTop;
        if (gop_poll_key(ConIn, top, rows, maxTop, &newTop) < 0) break;
        top = newTop;

        animFrame = (animFrame + 1) % ANIM_FRAME_COUNT;
        gop_render(gop, top, rows, animFrame);

        if (bs && bs->Stall) {
            bs->Stall(ANIM_FRAME_US);
        } else {
            UINTN n;
            for (n = 0; n < 2000000; n++) __asm__ volatile("pause");
        }
    }
}

/* GOP GUID: 9042A9DE-23DC-4A38-96FB-7ADED080516A */
static EFI_GUID gEfiGraphicsOutputProtocolGuid = {
    0x9042a9de, 0x23dc, 0x4a38, {0x96, 0xfb, 0x7a, 0xde, 0xd0, 0x80, 0x51, 0x6a}
};

EFI_STATUS EFIAPI efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut = SystemTable->ConOut;
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL *ConIn = SystemTable->ConIn;
    EFI_GRAPHICS_OUTPUT_PROTOCOL *gop = 0;

    (void)ImageHandle;

    split_lines((CHAR16 *)hello_message);

    if (SystemTable->BootServices) {
        SystemTable->BootServices->LocateProtocol(&gEfiGraphicsOutputProtocolGuid, 0, (void **)&gop);
    }

    if (gop && gop->Mode && gop->Mode->Info && gop->Mode->FrameBufferBase) {
        gop_pager_run(SystemTable->BootServices, gop, ConIn);
    } else if (ConOut) {
        text_pager_run(ConOut, ConIn);
    }

    return EFI_SUCCESS;
}

