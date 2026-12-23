#include "main.h"
#include "chatwindow.h"
#include "game/vehicle.h"
#include "NetworkTypes.h"
// 0x002a93f0
__declspec(selectany) CRunningScript* g_scriptThread;
// 0x002a92f0
__declspec(selectany) BYTE g_scriptBuffer[256];
// 0x002a92a8
__declspec(selectany) DWORD* g_scriptVariables[18];
// 0x002a93f4
__declspec(selectany) DWORD g_scriptLastOpcode;
// 0x002a93f8
__declspec(selectany) BOOL g_scriptLocalDebug;
// 0x001173b8
ScriptCommandProcessorAddress g_scriptProcessOneCommand = {0x00469EB0};
// 0x00125a58
__declspec(selectany) int g_gameExceptionCount;

// 0x000609b0
int __stdcall GameExceptionFilter(DWORD code, EXCEPTION_POINTERS* pointers, const char* warning)
{
    if (g_pChat)
    {
        if (!strcmp(warning, "opcode"))
        {
            if (g_scriptLastOpcode == 0x6E7)
            {
                g_pChat->AddDebugMessage("Warning(add_car_component %u): Exception 0x%X at 0x%X", g_vehicleLastComponent, code, pointers->ContextRecord->Eip);
                return EXCEPTION_EXECUTE_HANDLER;
            }
            g_pChat->AddDebugMessage("Warning(opcode 0x%X): Exception 0x%X at 0x%X", g_scriptLastOpcode, code, pointers->ContextRecord->Eip);
        }
        else
            g_pChat->AddDebugMessage("Warning(%s): Exception 0x%X at 0x%X", warning, code, pointers->ContextRecord->Eip);
    }
    if (g_gameExceptionCount < 10)
    {
        ++g_gameExceptionCount;
        return EXCEPTION_EXECUTE_HANDLER;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

// 0x000b22d0
DWORD Scripting::ExecBuffer()
{
    g_scriptLocalDebug = TRUE;
    __asm
    {
        mov eax, OFFSET g_scriptBuffer
        mov ecx, g_scriptThread
        mov [ecx + 0x14], eax
        call g_scriptProcessOneCommand
        mov ecx, g_scriptThread
        mov eax, [ecx + 0xC5] // the result: the thread's condition flag
    }
    g_scriptLocalDebug = FALSE;
}

// 0x000b2310
DWORD __cdecl Scripting::ProcessCommand(const OpcodeInfo* command, ...)
{
    va_list args;
    const char* format = command->parameters;
    va_start(args, command);
    memcpy(g_scriptBuffer, &command->opcode, 2);
    int position = 2;
    WORD variables = 0;
    for (int i = 0; i < 18; i++)
        g_scriptThread->locals[i] = 0;
    g_scriptLastOpcode = command->opcode;
    while (*format)
    {
        switch (*format)
        {
            case 'i':
            {
                DWORD value = va_arg(args, DWORD);
                g_scriptBuffer[position] = 1;
                position++;
                memcpy(&g_scriptBuffer[position], &value, 4);
                position += 4;
                break;
            }
            case 'f':
            {
                float value = (float)va_arg(args, double);
                g_scriptBuffer[position] = 6;
                position++;
                memcpy(&g_scriptBuffer[position], &value, 4);
                position += 4;
                break;
            }
            case 'v':
            {
                DWORD* value = va_arg(args, DWORD*);
                g_scriptBuffer[position] = 3;
                position++;
                g_scriptVariables[variables] = value;
                g_scriptThread->locals[variables] = *value;
                memcpy(&g_scriptBuffer[position], &variables, 2);
                position += 2;
                variables++;
                break;
            }
            case 's':
            {
                const char* text = va_arg(args, const char*);
                BYTE length = (BYTE)strlen(text);
                g_scriptBuffer[position] = 14;
                position++;
                g_scriptBuffer[position] = length;
                position++;
                memcpy(&g_scriptBuffer[position], text, length);
                position += length;
                break;
            }
            case 'z':
            {
                g_scriptBuffer[position] = 0;
                position++;
                break;
            }
            default:
            {
                return 0;
            }
        }
        ++format;
    }
    va_end(args);
    DWORD result = 0;
    __try
    {
        result = ExecBuffer();
        if (variables)
        {
            for (int i = 0; i < variables; i++)
                *g_scriptVariables[i] = g_scriptThread->locals[i];
        }
    }
    __except (GameExceptionFilter(GetExceptionCode(), GetExceptionInformation(), "opcode")) {}
    return result;
}

// 0x000b2550
void Scripting::Initialize()
{
    g_scriptThread = (CRunningScript*)operator new(sizeof(CRunningScript));
    memset(g_scriptThread, 0, sizeof(CRunningScript));
}
