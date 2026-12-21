;============================================================================
;                                 ____         __            __
;   ____ _   _____   ____ ___    / __/  ___   / /_  _____   / /_
;  / __ `/  / ___/  / __ `__ \  / /_   / _ \ / __/ / ___/  / __ \
; / /_/ /  (__  )  / / / / / / / __/  /  __// /_  / /__   / / / /
; \__,_/  /____/  /_/ /_/ /_/ /_/     \___/ \__/  \___/  /_/ /_/
; ---------------------------------------------------------------------------
; asmfetch.inc - Header file containing external function definitions and
;                constants for asmfetch.asm.
;============================================================================

IFNDEF ASMFETCH_INC                         ; Filename: asmfetch.inc
ASMFETCH_INC EQU 0

INCLUDELIB  advapi32.lib                    ; Advanced Windows Base API
INCLUDELIB  iphlpapi.lib                    ; Windows Networking API
INCLUDELIB  kernel32.lib                    ; User-mode Windows Kernel API
INCLUDELIB  ntdll.lib                       ; Windows Native API

;----------------------------------------------------------------------------
; Win32 function prototypes
; x64 args in: RCX, RDX, R8, R9, stack
;----------------------------------------------------------------------------

; System
ExitProcess             PROTO uExitCode:DWORD
GetProcessHeap          PROTO
HeapAlloc               PROTO hHeap:QWORD, dwFlags:DWORD, dwBytes:QWORD
HeapFree                PROTO hHeap:QWORD, dwFlags:DWORD, lpMem:PTR
RegGetValueA            PROTO hkey:QWORD, lpSubKey:PTR BYTE, lpValue:PTR BYTE, dwFlags:DWORD, pdwType:PTR DWORD, pvData:PTR, pcbData:PTR DWORD

; Console I/O
GetStdHandle            PROTO nStdHandle:DWORD
WriteConsoleA           PROTO hConsoleOutput:QWORD, lpBuffer:PTR, nNumberOfCharsToWrite:DWORD, lpNumberOfCharsWritten:PTR DWORD, lpReserved:PTR
ReadConsoleA            PROTO hConsoleInput:QWORD, lpBuffer:PTR, nNumberOfCharsToRead:DWORD, lpNumberOfCharsRead:PTR DWORD, pInputControl:PTR
SetConsoleTextAttribute PROTO hConsoleOutput:QWORD, wAttributes:DWORD ; WORD
GetConsoleProcessList   PROTO lpdwProcessList:PTR DWORD, dwProcessList:DWORD
GetConsoleScreenBufferInfo PROTO hConsoleOutput:QWORD

; System Information
GetActiveProcessorCount PROTO GroupNumber:WORD
GetAdaptersInfo         PROTO AdapterInfo:QWORD, SizePointer:QWORD
GetComputerNameA        PROTO lpBuffer:PTR BYTE, nSize:PTR DWORD
GetDiskFreeSpaceExA     PROTO lpDirectoryName:PTR BYTE, lpFreeBytesAvailableToCaller:PTR QWORD, lpTotalNumberOfBytes:PTR QWORD, lpTotalNumberOfFreeBytes:PTR QWORD
GetLogicalDriveStringsA PROTO nBufferLength:DWORD, lpBuffer:PTR BYTE
GetNativeSystemInfo     PROTO lpSystemInfo:PTR SYSTEM_INFO
GetProductInfo          PROTO dwOSMajorVersion:DWORD, dwOSMinorVersion:DWORD, dwSpMajorVersion:DWORD, dwSpMinorVersion:DWORD, pdwReturnedProductType:PTR DWORD
GetTickCount64          PROTO
GlobalMemoryStatusEx    PROTO lpBuffer:PTR MEMORYSTATUSEX
RtlGetVersion           PROTO lpVersionInformation:PTR RTL_OSVERSIONINFOEXW
EnumDisplayDevicesA     PROTO
EnumDisplaySettingsA    PROTO

;----------------------------------------------------------------------------
; Constants
;----------------------------------------------------------------------------

; Win32 handles and flags
STD_INPUT_HANDLE                EQU -10
STD_OUTPUT_HANDLE               EQU -11
ALL_PROCESSOR_GROUPS            EQU 0FFFFh
HKEY_LOCAL_MACHINE              EQU 80000002h
RRF_RT_REG_SZ                   EQU 2h
RRF_RT_REG_DWORD                EQU 10h
ERROR_BUFFER_OVERFLOW           EQU 6Fh

; From WINCON.H
; Console Screen Buffer attribute flags
FOREGROUND_BLUE                 EQU 0001h
FOREGROUND_GREEN                EQU 0002h
FOREGROUND_RED                  EQU 0004h
FOREGROUND_INTENSITY            EQU 0008h
BACKGROUND_BLUE                 EQU 0010h
BACKGROUND_GREEN                EQU 0020h
BACKGROUND_RED                  EQU 0040h
BACKGROUND_INTENSITY            EQU 0080h
COMMON_LVB_LEADING_BYTE         EQU 0100h
COMMON_LVB_TRAILING_BYTE        EQU 0200h
COMMON_LVB_GRID_HORIZONTAL      EQU 0400h
COMMON_LVB_GRID_LVERTICAL       EQU 0800h
COMMON_LVB_GRID_RVERTICAL       EQU 1000h
COMMON_LVB_REVERSE_VIDEO        EQU 4000h
COMMON_LVB_UNDERSCORE           EQU 8000h

; Display
CCHDEVICENAME                   EQU 32
CCHFORMNAME                     EQU 32
ENUM_CURRENT_SETTINGS           EQU -1
DISPLAY_DEVICE_ATTACHED_TO_DESKTOP EQU 1
DISPLAY_DEVICE_PRIMARY_DEVICE   EQU 4
DISPLAY_DEVICE_MIRRORING_DRIVER EQU 8
DISPLAY_DEVICE_VGA_COMPATIBLE   EQU 16
DEVICE_STRING_LENGTH            EQU 128

; IP_ADAPTER_INFO limits 
MAX_ADAPTER_ADDRESS_LENGTH      EQU 8
MAX_ADAPTER_DESCRIPTION_LENGTH  EQU 128
MAX_ADAPTER_NAME_LENGTH         EQU 256
IP_STRING_LENGTH                EQU 16

; Size units
KIBIBYTE                        EQU 1024
MEBIBYTE                        EQU 1024 * 1024
GIBIBYTE                        EQU 1024 * 1024 * 1024

; asmfetch
MaxBuf                          EQU 256

;----------------------------------------------------------------------------
; Structure Definitions
;----------------------------------------------------------------------------

; Structures populated by GetConsoleScreenBufferInfo.
COORD STRUCT
    X WORD ?
    Y WORD ?
COORD ENDS

SMALL_RECT STRUCT
    Left    WORD ?
    Top     WORD ?
    Right   WORD ?
    Bottom  WORD ?
SMALL_RECT ENDS

CONSOLE_SCREEN_BUFFER_INFO STRUCT
    dwSize              COORD <>
    dwCursorPosition    COORD <>
    wAttributes         WORD ?
    srWindow            SMALL_RECT <>
    dwMaximumWindowSize COORD <>
CONSOLE_SCREEN_BUFFER_INFO ENDS

; Structure used by GetNativeSystemInfo.
SYSTEM_INFO STRUCT
    wProcessorArchitecture      WORD    ?
    wReserved                   WORD    ?
    dwPageSize                  DWORD   ?
    lpMinimumApplicationAddress QWORD   ?
    lpMaximumApplicationAddress QWORD   ?
    dwActiveProcessorMask       QWORD   ?
    dwNumberOfProcessors        DWORD   ?
    dwProcessorType             DWORD   ?
    dwAllocationGranularity     DWORD   ?
    wProcessorLevel             WORD    ?
    wProcessorRevision          WORD    ?
SYSTEM_INFO ENDS

; Structure used by GlobalMemoryStatusEx; contains both physical and virtual memory state.
MEMORYSTATUSEX STRUCT
    dwLength                    DWORD   ?
    dwMemoryLoad                DWORD   ?
    ullTotalPhys                QWORD   ?
    ullAvailPhys                QWORD   ?
    ullTotalPageFile            QWORD   ?
    ullAvailPageFile            QWORD   ?
    ullTotalVirtual             QWORD   ?
    ullAvailVirtual             QWORD   ?
    ullAvailExtendedVirtual     QWORD   ?
MEMORYSTATUSEX ENDS

; Structure used by RtlGetVersion; contains operating system version information.
RTL_OSVERSIONINFOEXW STRUCT
    dwOSVersionInfoSize         DWORD   ?
    dwMajorVersion              DWORD   ?
    dwMinorVersion              DWORD   ?
    dwBuildNumber               DWORD   ?
    dwPlatformId                DWORD   ?
    szCSDVersion                WORD    128 DUP (?)
    wServicePackMajor           WORD    ?
    wServicePackMinor           WORD    ?
    wSuiteMask                  WORD    ?
    wProductType                WORD    ?
    wReserved                   WORD    ?
RTL_OSVERSIONINFOEXW ENDS

; Structures used by GetAdaptersInfo; contains information about a particular network adapter.
; PIP_ADDR_STRING: Pointer to an IP_ADDR_STRING structure
PIP_ADDR_STRING TYPEDEF PTR IP_ADDR_STRING

IP_ADDR_STRING STRUCT 8
    Next                        PIP_ADDR_STRING ? ; Pointer to next IP_ADDR_STRING struct
    IpAddress                   BYTE  IP_STRING_LENGTH DUP (?) ; char array
    IpMask                      BYTE  IP_STRING_LENGTH DUP (?) ; char array
    Context                     DWORD ?           ; DWORD
IP_ADDR_STRING ENDS

; PIP_ADAPTER_INFO: Pointer to an IP_ADAPTER_INFO structure
PIP_ADAPTER_INFO TYPEDEF PTR IP_ADAPTER_INFO

IP_ADAPTER_INFO STRUCT 8
    Next                        PIP_ADAPTER_INFO ? ; Pointer to next IP_ADAPTER_INFO structure
    ComboIndex                  DWORD ?            ; DWORD
    AdapterName                 BYTE  MAX_ADAPTER_NAME_LENGTH + 4 DUP (?) ; char array
    Description                 BYTE  MAX_ADAPTER_DESCRIPTION_LENGTH + 4 DUP (?) ; char array
    AddressLength               DWORD ?            ; UINT
    Address                     BYTE  MAX_ADAPTER_ADDRESS_LENGTH DUP (?) ; BYTE
    Index                       DWORD ?            ; DWORD
    dwType                      DWORD ?            ; UINT (renamed from 'Type' due to ml64 syntax error)
    DhcpEnabled                 DWORD ?            ; UINT
    CurrentIpAddress            PIP_ADDR_STRING ?  ; PIP_ADDR_STRING
    IpAddressList               IP_ADDR_STRING <>  ; Linked list of IP_ADDR_STRING structures
    GatewayList                 IP_ADDR_STRING <>  ; Linked list of IP_ADDR_STRING structures
    DhcpServer                  IP_ADDR_STRING <>  ; Linked list of IP_ADDR_STRING structures
    HaveWins                    DWORD ?            ; BOOL
    PrimaryWinsServer           IP_ADDR_STRING <>  ; Linked list of IP_ADDR_STRING structures
    SecondaryWinsServer         IP_ADDR_STRING <>  ; Linked list of IP_ADDR_STRING structures
    LeaseObtained               QWORD ?            ; time_t (64-bit)
    LeaseExpires                QWORD ?            ; time_t (64-bit)
IP_ADAPTER_INFO ENDS

; Structures used by EnumDisplayDevicesA and EnumDisplaySettingsA
DISPLAY_DEVICEA STRUCT
    cb              DWORD ?
    DeviceName      BYTE 32 DUP(?)
    DeviceString    BYTE 128 DUP(?)
    StateFlags      DWORD ?
    DeviceID        BYTE 128 DUP(?)
    DeviceKey       BYTE 128 DUP(?)
DISPLAY_DEVICEA ENDS

DEVMODEA STRUCT
    dmDeviceName    BYTE 32 DUP(?)
    dmSpecVersion   WORD ?
    dmDriverVersion WORD ?
    dmSize          WORD ?
    dmDriverExtra   WORD ?
    dmFields        DWORD ?

    UNION
        STRUCT
            dmOrientation   SWORD ?
            dmPaperSize     SWORD ?
            dmPaperLength   SWORD ?
            dmPaperWidth    SWORD ?
            dmScale         SWORD ?
            dmCopies        SWORD ?
            dmDefaultSource SWORD ?
            dmPrintQuality  SWORD ?
        ENDS

        STRUCT
            dmPositionX             SDWORD ?
            dmPositionY             SDWORD ?
            dmDisplayOrientation    DWORD ?
            dmDisplayFixedOutput    DWORD ?
        ENDS
    ENDS

    dmColor         SWORD ?
    dmDuplex        SWORD ?
    dmYResolution   SWORD ?
    dmTTOption      SWORD ?
    dmCollate       SWORD ?

    dmFormName      BYTE 32 DUP(?)
    dmLogPixels     WORD ?
    dmBitsPerPel    DWORD ?
    dmPelsWidth     DWORD ?
    dmPelsHeight    DWORD ?

    UNION
        dmDisplayFlags DWORD ?
        dmNup          DWORD ?
    ENDS

    dmDisplayFrequency DWORD ?
    dmICMMethod        DWORD ?
    dmICMIntent        DWORD ?
    dmMediaType        DWORD ?
    dmDitherType       DWORD ?
    dmReserved1        DWORD ?
    dmReserved2        DWORD ?
    dmPanningWidth     DWORD ?
    dmPanningHeight    DWORD ?
DEVMODEA ENDS
ENDIF                                       ; ASMFETCH_INC
