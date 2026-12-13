/* Minimal x86-64 UEFI application. No disk or NVRAM writes. */
typedef unsigned long long EFI_STATUS;
typedef unsigned int UINT32;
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

typedef struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;
struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL {
    void *Reset;
    EFI_STATUS (EFIAPI *OutputString)(EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *, CHAR16 *);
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

EFI_STATUS EFIAPI efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    (void)ImageHandle;
    if (SystemTable->ConOut) {
        SystemTable->ConOut->OutputString(SystemTable->ConOut,
            hello_message);
    }
    if (SystemTable->ConIn) {
        EFI_INPUT_KEY key;
        while (SystemTable->ConIn->ReadKeyStroke(SystemTable->ConIn, &key) == EFI_NOT_READY) {
            __asm__ volatile("pause");
        }
    }
    return EFI_SUCCESS;
}
