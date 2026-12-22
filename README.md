# Remote Commands

Downloading:
[RCMD.tar.gz] https://github.com/user-attachments/files/36697332/RCMD.tar.gz

It is a command library that provides several functions and callbacks so your server no longer needs to rely on external plugins for command processing.

1. `RCMD:` is a function used to define a command—simply place your code inside it. For example:

```pawn
RCMD:godmode(playerid, params[])
{
    SetPlayerHealth(playerid, 999999.00);
    SetPlayerArmour(playerid, 999999.00);
    return 1;
}
```

2. `RNAME:` is a built-in alias feature from the `remote_command.inc` library. Here is an example:

```pawn
RNAME:godmode(modegod, immune)
```
You can place this either above or below the command without adding a semicolon (`;`).

3. `OnPlayerCommandReceived(playerid, cmdtext[])` works just like ZCMD. Its functions include:
- Validating whether a player is allowed to execute commands (e.g., checking if the player is logged in, muted, or AFK)
- Preventing command spam (anti-flood / command cooldowns), and logging all command text typed by players

4. `OnPlayerCommandPerformed(playerid, cmdtext[], success)` works just like ZCMD. Its functions include:
- Handling error messages when a player types an unregistered command (`success == 0`)
- Replacing the default GTA message `"SERVER: Unknown command."`
- Running follow-up actions after a command succeeds (e.g., starting a cooldown timer after a command executes successfully)
- `success` Parameter: Returns `1` (or the return value of that command) if the command is found and executed successfully
- Returns `0` if the command is not found or if the command returns `return 0;`
- Return Value:
  - `return 1;`: Indicates that the command has been handled, preventing the default SA-MP message (`Unknown command`) from appearing.
  - `return 0;`: Allows SA-MP to display the default `"SERVER: Unknown command."` message.
