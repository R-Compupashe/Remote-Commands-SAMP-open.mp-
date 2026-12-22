#if defined _rcmd_included
    #endinput
#endif
#define _rcmd_included

#if !defined MAX_RCMD_NAME
    #define MAX_RCMD_NAME (32)
#endif

#if !defined isnull
    #define isnull(%1) ((!(%1[0])) || (((%1[0]) == '\1') && (!(%1[1]))))
#endif

#define RCMD:%1(%2) \
    forward rcmd_%1(%2); \
    public rcmd_%1(%2)

#define cmdcall::%1(%2) \
    rcmd_%1(%2)

#define _RNAME_FUNC(%0,%1) \
    forward rcmd_%1(playerid, params[]); \
    public rcmd_%1(playerid, params[]) return rcmd_%0(playerid, params);

#define _RNAME_N(%0,%1,%2,%3,%4,%5,%6,%7,%8,%9,%10,%11,...) _RNAME_DO_%11
#define _RNAME_DO_1(%0,%1)                          _RNAME_FUNC(%0,%1)
#define _RNAME_DO_2(%0,%1,%2)                       _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2)
#define _RNAME_DO_3(%0,%1,%2,%3)                    _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2) _RNAME_FUNC(%0,%3)
#define _RNAME_DO_4(%0,%1,%2,%3,%4)                 _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2) _RNAME_FUNC(%0,%3) _RNAME_FUNC(%0,%4)
#define _RNAME_DO_5(%0,%1,%2,%3,%4,%5)              _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2) _RNAME_FUNC(%0,%3) _RNAME_FUNC(%0,%4) _RNAME_FUNC(%0,%5)
#define _RNAME_DO_6(%0,%1,%2,%3,%4,%5,%6)           _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2) _RNAME_FUNC(%0,%3) _RNAME_FUNC(%0,%4) _RNAME_FUNC(%0,%5) _RNAME_FUNC(%0,%6)
#define _RNAME_DO_7(%0,%1,%2,%3,%4,%5,%6,%7)        _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2) _RNAME_FUNC(%0,%3) _RNAME_FUNC(%0,%4) _RNAME_FUNC(%0,%5) _RNAME_FUNC(%0,%6) _RNAME_FUNC(%0,%7)
#define _RNAME_DO_8(%0,%1,%2,%3,%4,%5,%6,%7,%8)     _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2) _RNAME_FUNC(%0,%3) _RNAME_FUNC(%0,%4) _RNAME_FUNC(%0,%5) _RNAME_FUNC(%0,%6) _RNAME_FUNC(%0,%7) _RNAME_FUNC(%0,%8)
#define _RNAME_DO_9(%0,%1,%2,%3,%4,%5,%6,%7,%8,%9)  _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2) _RNAME_FUNC(%0,%3) _RNAME_FUNC(%0,%4) _RNAME_FUNC(%0,%5) _RNAME_FUNC(%0,%6) _RNAME_FUNC(%0,%7) _RNAME_FUNC(%0,%8) _RNAME_FUNC(%0,%9)
#define _RNAME_DO_10(%0,%1,%2,%3,%4,%5,%6,%7,%8,%9,%10) _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2) _RNAME_FUNC(%0,%3) _RNAME_FUNC(%0,%4) _RNAME_FUNC(%0,%5) _RNAME_FUNC(%0,%6) _RNAME_FUNC(%0,%7) _RNAME_FUNC(%0,%8) _RNAME_FUNC(%0,%9) _RNAME_FUNC(%0,%10)

#define RNAME:%0(%1); \
    _RNAME_N(%0, %1, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1)(%0, %1)

forward OnPlayerCommandReceived(playerid, cmdtext[]);
forward OnPlayerCommandPerformed(playerid, cmdtext[], success);

public OnPlayerCommandText(playerid, cmdtext[])
{
    #if defined OnPlayerCommandReceived
        if (!OnPlayerCommandReceived(playerid, cmdtext))
        {
            return 1;
        }
    #endif

    new func_name[MAX_RCMD_NAME + 6] = "rcmd_", pos = 1, idx = 5;

    while (cmdtext[pos] > ' ' && idx < sizeof(func_name) - 1)
    {
        new ch = cmdtext[pos++];
        if (ch >= 'A' && ch <= 'Z') ch += 32;
        func_name[idx++] = ch;
    }
    func_name[idx] = '\0';

    while (cmdtext[pos] == ' ') pos++;

    new success = 0;
    if (funcidx(func_name) != -1)
    {
        if (cmdtext[pos] != '\0')
        {
            success = CallLocalFunction(func_name, "is", playerid, cmdtext[pos]);
        }
        else
        {
            success = CallLocalFunction(func_name, "is", playerid, "\1");
        }
    }

    #if defined OnPlayerCommandPerformed
        return OnPlayerCommandPerformed(playerid, cmdtext, success);
    #else
        return success;
    #endif
}

#if defined _ALS_OnPlayerCommandText
    #undef OnPlayerCommandText
#else
    #define _ALS_OnPlayerCommandText
#endif
#define OnPlayerCommandText RCMD_OnPlayerCommandText
#if defined RCMD_OnPlayerCommandText
    forward RCMD_OnPlayerCommandText(playerid, cmdtext[]);
#endif

/*#if defined _rcmd_included
    #endinput
#endif
#define _rcmd_included

#if !defined MAX_RCMD_NAME
    #define MAX_RCMD_NAME (32)
#endif

// Mengecek apakah parameter command kosong (kompatibel dengan sscanf2)
#if !defined isnull
    #define isnull(%1) ((!(%1[0])) || (((%1[0]) == '\1') && (!(%1[1]))))
#endif

// =========================================================================
// MACRO UTAMA: RCMD, cmdcall::, dan RNAME
// =========================================================================

// Deklarasi command utama: RCMD:help(playerid, params[])
#define RCMD:%1(%2) \
    forward rcmd_%1(%2); \
    public rcmd_%1(%2)

// Pemanggil command lain: return cmdcall::help(playerid, params);
#define cmdcall::%1(%2) \
    rcmd_%1(%2)

// Helper untuk membuat fungsi alias langsung saat compile-time
#define _RNAME_FUNC(%0,%1) \
    forward rcmd_%1(playerid, params[]); \
    public rcmd_%1(playerid, params[]) return rcmd_%0(playerid, params);

// Variadic Preprocessor untuk mendukung 1 sampai 10 alias sekaligus dalam satu RNAME:
#define _RNAME_N(%0,%1,%2,%3,%4,%5,%6,%7,%8,%9,%10,%11,...) _RNAME_DO_%11
#define _RNAME_DO_1(%0,%1)                          _RNAME_FUNC(%0,%1)
#define _RNAME_DO_2(%0,%1,%2)                       _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2)
#define _RNAME_DO_3(%0,%1,%2,%3)                    _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2) _RNAME_FUNC(%0,%3)
#define _RNAME_DO_4(%0,%1,%2,%3,%4)                 _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2) _RNAME_FUNC(%0,%3) _RNAME_FUNC(%0,%4)
#define _RNAME_DO_5(%0,%1,%2,%3,%4,%5)              _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2) _RNAME_FUNC(%0,%3) _RNAME_FUNC(%0,%4) _RNAME_FUNC(%0,%5)
#define _RNAME_DO_6(%0,%1,%2,%3,%4,%5,%6)           _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2) _RNAME_FUNC(%0,%3) _RNAME_FUNC(%0,%4) _RNAME_FUNC(%0,%5) _RNAME_FUNC(%0,%6)
#define _RNAME_DO_7(%0,%1,%2,%3,%4,%5,%6,%7)        _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2) _RNAME_FUNC(%0,%3) _RNAME_FUNC(%0,%4) _RNAME_FUNC(%0,%5) _RNAME_FUNC(%0,%6) _RNAME_FUNC(%0,%7)
#define _RNAME_DO_8(%0,%1,%2,%3,%4,%5,%6,%7,%8)     _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2) _RNAME_FUNC(%0,%3) _RNAME_FUNC(%0,%4) _RNAME_FUNC(%0,%5) _RNAME_FUNC(%0,%6) _RNAME_FUNC(%0,%7) _RNAME_FUNC(%0,%8)
#define _RNAME_DO_9(%0,%1,%2,%3,%4,%5,%6,%7,%8,%9)  _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2) _RNAME_FUNC(%0,%3) _RNAME_FUNC(%0,%4) _RNAME_FUNC(%0,%5) _RNAME_FUNC(%0,%6) _RNAME_FUNC(%0,%7) _RNAME_FUNC(%0,%8) _RNAME_FUNC(%0,%9)
#define _RNAME_DO_10(%0,%1,%2,%3,%4,%5,%6,%7,%8,%9,%10) _RNAME_FUNC(%0,%1) _RNAME_FUNC(%0,%2) _RNAME_FUNC(%0,%3) _RNAME_FUNC(%0,%4) _RNAME_FUNC(%0,%5) _RNAME_FUNC(%0,%6) _RNAME_FUNC(%0,%7) _RNAME_FUNC(%0,%8) _RNAME_FUNC(%0,%9) _RNAME_FUNC(%0,%10)

// Penulisan alias tanpa tanda kutip: RNAME:help(h, hplayers);
#define RNAME:%0(%1); \
    _RNAME_N(%0, %1, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1)(%0, %1)

// =========================================================================
// EKSEKUSI COMMAND (ONPLAYERCOMMANDTEXT + RECEIVED & PERFORMED)
// =========================================================================

forward OnPlayerCommandReceived(playerid, cmdtext[]);
forward OnPlayerCommandPerformed(playerid, cmdtext[], success);

public OnPlayerCommandText(playerid, cmdtext[])
{
    // 1. Panggil OnPlayerCommandReceived
    #if defined OnPlayerCommandReceived
        if (!OnPlayerCommandReceived(playerid, cmdtext))
        {
            return 1;
        }
    #endif

    new func_name[MAX_RCMD_NAME + 6] = "rcmd_", pos = 1, idx = 5;

    // 2. Ekstrak nama command setelah '/' dan ubah ke huruf kecil (lowercase)
    while (cmdtext[pos] > ' ' && idx < sizeof(func_name) - 1)
    {
        new ch = cmdtext[pos++];
        if (ch >= 'A' && ch <= 'Z') ch += 32;
        func_name[idx++] = ch;
    }
    func_name[idx] = '\0';

    // Lewati spasi antara command dan parameter
    while (cmdtext[pos] == ' ') pos++;

    // 3. Cari dan eksekusi fungsi public rcmd_namacommand
    new success = 0;
    if (funcidx(func_name) != -1)
    {
        if (cmdtext[pos] != '\0')
        {
            success = CallLocalFunction(func_name, "is", playerid, cmdtext[pos]);
        }
        else
        {
            success = CallLocalFunction(func_name, "is", playerid, "\1");
        }
    }

    // 4. Panggil OnPlayerCommandPerformed
    #if defined OnPlayerCommandPerformed
        return OnPlayerCommandPerformed(playerid, cmdtext, success);
    #else
        return success;
    #endif
}

// ALS Hook untuk OnPlayerCommandText
#if defined _ALS_OnPlayerCommandText
    #undef OnPlayerCommandText
#else
    #define _ALS_OnPlayerCommandText
#endif
#define OnPlayerCommandText RCMD_OnPlayerCommandText
#if defined RCMD_OnPlayerCommandText
    forward RCMD_OnPlayerCommandText(playerid, cmdtext[]);
#endif*/ // Backup