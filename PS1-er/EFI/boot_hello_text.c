/* Minimal x86-64 UEFI application. No disk or NVRAM writes. */
typedef unsigned long long EFI_STATUS;
typedef unsigned long long UINTN;
typedef unsigned int UINT32;
typedef int INT32;
typedef unsigned short CHAR16;
typedef void *EFI_HANDLE;
#define EFIAPI __attribute__((ms_abi))
#define EFI_SUCCESS 0ULL
#define EFI_NOT_READY 0x8000000000000006ULL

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

typedef struct {
    EFI_TABLE_HEADER Hdr;
    CHAR16 *FirmwareVendor;
    UINT32 FirmwareRevision;
    EFI_HANDLE ConsoleInHandle;
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL *ConIn;
    EFI_HANDLE ConsoleOutHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut;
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

/* --- Simple scrollback pager for the text above --- */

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

static void render(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut, UINTN top, UINTN rows)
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
    ConOut->OutputString(ConOut, L"[Up/Down] scroll  [PgUp/PgDn] page  [Q] quit");
}

EFI_STATUS EFIAPI efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut = SystemTable->ConOut;
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL *ConIn = SystemTable->ConIn;
    UINTN cols = 80, rows = 25;
    UINTN top, maxTop;

    (void)ImageHandle;

    if (!ConOut) return EFI_SUCCESS;

    split_lines((CHAR16 *)hello_message);

    if (ConOut->QueryMode) {
        ConOut->QueryMode(ConOut, (UINTN)ConOut->Mode->Mode, &cols, &rows);
    }
    (void)cols;
    if (rows < 2) rows = 2;

    top = 0;
    maxTop = (total_lines > rows - 1) ? total_lines - (rows - 1) : 0;

    render(ConOut, top, rows);

    if (!ConIn) return EFI_SUCCESS;

    for (;;) {
        EFI_INPUT_KEY key;
        EFI_STATUS status;
        UINTN newTop = top;

        while ((status = ConIn->ReadKeyStroke(ConIn, &key)) == EFI_NOT_READY) {
            __asm__ volatile("pause");
        }
        if (status != EFI_SUCCESS) continue;

        if (key.UnicodeChar == L'q' || key.UnicodeChar == L'Q') break;

        switch (key.ScanCode) {
            case 0x01: /* Up */
                newTop = (top > 0) ? top - 1 : 0;
                break;
            case 0x02: /* Down */
                newTop = (top < maxTop) ? top + 1 : maxTop;
                break;
            case 0x09: /* Page Up */
                newTop = (top > rows - 1) ? top - (rows - 1) : 0;
                break;
            case 0x0A: /* Page Down */
                newTop = top + (rows - 1);
                if (newTop > maxTop) newTop = maxTop;
                break;
            case 0x17: /* Escape */
                goto done;
            default:
                continue;
        }
        if (newTop != top) {
            top = newTop;
            render(ConOut, top, rows);
        }
    }

done:
    return EFI_SUCCESS;
}
