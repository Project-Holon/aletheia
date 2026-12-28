/*
 * file:     dwc_error.c
 * unit:     yes
 * function: DWC_GetLastError, DWC_GetLastErrorEx, DWC_ClearError, DWCi_IsError, DWCi_SetError
 * address:  0x02059E18
 * region:   arm9
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * Merged by tools/restructure.py from the src/matched files of these functions.
 *
 * Return whether the global word at 0x02146AA4 is non-zero.  The same
 * library name (CTRDGi_IsTaskAvailable) appears in layout/symbols_sdk.json
 * at several addresses, and the duplicate-name collapse in match.py's SDK
 * address index drops this one, so the `sdk` class cannot attest a call to
 * it; matching the bytes here supplies the missing witness.
 * TwlDWC libdwccommon dwc_error.o.
 * The paired store is an inline stm.
 *
 * symbols:
 *   stDwcLastError 0x02146AA4 data a4
 */
typedef struct {
    int lastError;
    int errorCode;
} DWCErrorState;

int DWC_GetLastError(int *errorCode);
int DWC_GetLastErrorEx(int *errorCode, int *errorType);
void DWC_ClearError(void);
int DWCi_IsError(void);
void DWCi_SetError(int error, int errorCode);



static DWCErrorState stDwcLastError;



int DWC_GetLastError(int *errorCode)
{
    if (errorCode != 0) {
        *errorCode = stDwcLastError.errorCode;
    }
    return stDwcLastError.lastError;
}



/*
 * sdk:      DWC_GetLastErrorEx (libdwccommon.TWL.HYB.a dwc_error.o)
 */
int DWC_GetLastErrorEx(int *errorCode, int *errorType)
{
    if (errorCode != 0)
        *errorCode = stDwcLastError.errorCode;
    if (errorType != 0) {
        switch (stDwcLastError.lastError) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 8:
            *errorType = 6;
            break;
        case 6:
            *errorType = 3;
            break;
        case 22:
            *errorType = 2;
            break;
        case 7:
            *errorType = 4;
            break;
        case 10:
        case 11:
        case 12:
        case 21:
            *errorType = 1;
            break;
        case 1:
        case 9:
            *errorType = 7;
            break;
        case 13:
            *errorType = 5;
            break;
        case 14:
        case 16:
        case 18:
            *errorType = 6;
            break;
        case 15:
        case 17:
        case 19:
        case 20:
            *errorType = 2;
            break;
        case 0:
        default:
            *errorType = 0;
            break;
        }
    }
    return stDwcLastError.lastError;
}



void DWC_ClearError(void)
{
    if (stDwcLastError.lastError != 9) {
        stDwcLastError.lastError = 0;
        stDwcLastError.errorCode = 0;
    }
}


int DWCi_IsError(void)
{
    return stDwcLastError.lastError != 0;
}


void DWCi_SetError(int error, int errorCode)
{
    if (stDwcLastError.lastError != 9) {
        stDwcLastError.lastError = error;
        stDwcLastError.errorCode = errorCode;
    }
}
