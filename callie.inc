;Callie Russell
; callie.inc - game play: dice, results, money, game menu, save, bet

.data
; ---------- bet ----------
betPrompt BYTE "Enter your bet: $", 0
badBetMsg BYTE "Bet must be at least $1 and no more than your total.", 0
bet       DWORD 0          ; how much the player is betting

; ---------- dice messages ----------
die1Msg   BYTE "   Die #1: ", 0
die2Msg   BYTE "   Die #2: ", 0
totalMsg  BYTE "   TOTAL: ", 0

; ---------- result messages ----------
winMsg    BYTE "Winner!! New Total: $", 0
loseMsg   BYTE "Sorry, you lose!! New Total: $", 0
pushMsg   BYTE "PUSH!! New Total: $", 0
brokeMsg  BYTE "You're Broke!", 0

; ---------- game menu ----------
gameMenuMsg   BYTE "----- GAME MENU -----", 0Dh, 0Ah
              BYTE "1. Roll Dice", 0Dh, 0Ah
              BYTE "2. Save Game", 0Dh, 0Ah, 0
gameChoiceMsg BYTE "Enter choice: ", 0
badChoiceMsg  BYTE "Invalid choice, try again.", 0

; ---------- save game ----------
savedMsg     BYTE "Game saved!", 0
saveErrMsg   BYTE "Error: could not save game.", 0
saveHandle   HANDLE ?      ; file handle from CreateFile
saveBytes    DWORD ?       ; number of bytes written

; ---------- variables ----------
die1      DWORD ?          ; first die
die2      DWORD ?          ; second die
total     DWORD ?          ; die1 + die2
money     SDWORD 0         ; player's money (Jamar sets to 100 or loads it)
brokeFlag DWORD 0          ; 1 = player is broke, 0 = still playing

.code
; PlayRoll
; Rolls both dice, prints, and stores sum in total
PlayRoll PROC
    ; roll die #1
    call RollDie
    mov  die1, eax         ; save eax into die1
    mov  edx, OFFSET die1Msg
    call WriteString       ; prints "Die #1"
    call WriteDec          ; prints num in eax

    ; roll die #2
    call RollDie
    mov  die2, eax         ; save eax into die2
    mov  edx, OFFSET die2Msg
    call WriteString       ; prints "Die #2"
    call WriteDec          ; prints num in eax

    ; add them up
    mov  eax, die1         ; eax = die1
    add  eax, die2         ; eax = die1 + die2
    mov  total, eax        ; save sum in total
    mov  edx, OFFSET totalMsg
    call WriteString
    call WriteDec
