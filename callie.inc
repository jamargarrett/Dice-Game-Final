;Callie Russell

.data

betPrompt BYTE "Enter your bet: $", 0
badBetMsg BYTE "Bet must be at least $1 and no more than your total.", 0
bet       DWORD 0          ; how much the player is betting
die1Msg   BYTE "   Die #1: ", 0
die2Msg   BYTE "   Die #2: ", 0
totalMsg  BYTE "   TOTAL: ", 0

winMsg    BYTE "Winner!! New Total: $", 0
loseMsg   BYTE "Sorry, you lose!! New Total: $", 0

pushMsg   BYTE "PUSH!! New Total: $", 0
brokeMsg  BYTE "You're Broke!", 0

gameMenuMsg  BYTE "----- GAME MENU -----", 0Dh, 0Ah
             BYTE "1. Roll Dice", 0Dh, 0Ah
             BYTE "2. Save Game", 0Dh, 0Ah, 0
gameChoiceMsg BYTE "Enter choice: ", 0
badChoiceMsg BYTE "Invalid choice, try again.", 0
savedMsg     BYTE "(GAME SAVED!)", 0
saveErrMsg   BYTE "Error: could not save game.", 0
saveHandle   HANDLE ?      ; file handle from CreateFile
saveBytes    DWORD ?       ; number of bytes written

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
    mov  die1, eax ;save eax into die1
    mov  edx, OFFSET die1Msg
    call WriteString ;prints "die #1"
    call WriteDec ;prints num in eax

    ; roll die #2
    call RollDie
    mov  die2, eax ;save eax into die2
    mov  edx, OFFSET die2Msg
    call WriteString ;prints "die #2"
    call WriteDec ;prints num in eax

    ; add them up
    mov  eax, die1 ;eax = die1
    add  eax, die2 ;eax = die1 + die2
    mov  total, eax ;save sum in total
    mov  edx, OFFSET totalMsg
    call WriteString
    call WriteDec
    call Crlf ;new line

    ret
PlayRoll ENDP

; RollDie
; Gives back a random num 1-6 in EAX
RollDie PROC
    mov  eax, 6
    call RandomRange
    inc  eax   ; add 1 so it's 1 to 6
    ret
RollDie ENDP

; CheckResult
; Looks at total, decides win / lose / push
; Updates money and prints the new total
; Sets brokeFlag to 1 if money hits $0
CheckResult PROC
    mov  brokeFlag, 0      ; start by assuming not broke

    ; winning totals: 7 or 11 
    mov  eax, total
    cmp  eax, 7
    je   WinRoll
    cmp  eax, 11
    je   WinRoll

    ; losing totals: 2, 3, or 12 
    cmp  eax, 2
    je   LoseRoll
    cmp  eax, 3
    je   LoseRoll
    cmp  eax, 12
    je   LoseRoll

    ; anything else is a push
    mov  edx, OFFSET pushMsg
    call WriteString
    jmp  ShowTotal

WinRoll:
    mov  eax, bet          ; EAX = bet amount
    add  money, eax        ; win the bet
    mov  eax, green        ; green text
    call SetTextColor      ;set color
    mov  edx, OFFSET winMsg ;puts address of winMsg into edx
    call WriteString
    jmp  ShowTotal

LoseRoll:
    mov  eax, bet          ; EAX = bet amount
    sub  money, eax        ; lose the bet
    cmp  money, 0          ; did money go below 0?
    jge  PrintLose         ; no -> print message
    mov  money, 0          ; yes -> don't let it go negative
PrintLose:
    mov  eax, red          ; red text
    call SetTextColor
    mov  edx, OFFSET loseMsg
    call WriteString

ShowTotal:
    mov  eax, money        ; print new total
    call WriteDec
    call Crlf
    mov  eax, lightGray    ; set color back to normal
    call SetTextColor

    ;broke check 
    cmp  money, 0          ; is money still above 0?
    jg   DoneCheck         ; yes -> keep playing
    mov  edx, OFFSET brokeMsg
    call WriteString
    call Crlf
    mov  brokeFlag, 1      ; tell GameMenu the player is broke

DoneCheck:
    ret
CheckResult ENDP

; GameMenu
; Shows Roll Dice / Save Game menu and repeats until
; the player saves or goes broke, then returns to main menu
GameMenu PROC
MenuTop:
    call Crlf
    mov  edx, OFFSET gameMenuMsg
    call WriteString       ; print the menu
    mov  edx, OFFSET gameChoiceMsg
    call WriteString       ; print "Enter choice: "
    call ReadChar          ; AL = key the player pressed
    call WriteChar         ; show the key on screen
    call Crlf

    cmp  al, '1'           ; picked Roll Dice?
    je   DoRoll
    cmp  al, '2'           ; picked Save Game?
    je   DoSave

    ; anything else is not a choice
    mov  edx, OFFSET badChoiceMsg
    call WriteString
    call Crlf
    jmp  MenuTop           ; show the menu again

DoRoll:
    call PlayRoll          ; roll and print the dice
    call CheckResult       ; win / lose / push
    cmp  brokeFlag, 1      ; is the player broke?
    je   LeaveGame         ; yes -> back to main menu
    jmp  MenuTop           ; no -> show game menu again

DoRoll:
    call GetBet            ; ask how much to bet
    call PlayRoll          ; roll and print the dice

DoSave:
    call SaveGame          ; save money to the file
                           ; then fall through to LeaveGame
LeaveGame:
    ret                    ; back to Jamar's main menu
GameMenu ENDP
; SaveGame
; Saves the player's money to their file (fileName)
; fileName is built by Jamar (name + ".txt")
SaveGame PROC
    ; open the file for writing (makes it if it doesn't exist)
    INVOKE CreateFile,
        ADDR fileName,          ; ptr to filename
        GENERIC_WRITE,          ; write to the file
        DO_NOT_SHARE,           ; share mode
        NULL,                   ; ptr to security attributes
        CREATE_ALWAYS,          ; overwrite an existing file
        FILE_ATTRIBUTE_NORMAL,  ; normal file attribute
        0                       ; not used
    mov  saveHandle, eax        ; save the file handle

    ; did the file open?
    cmp  eax, INVALID_HANDLE_VALUE
    je   SaveError              ; no -> print error

    ; write the money to the file
    INVOKE WriteFile,
        saveHandle,             ; handle to output file
        ADDR money,             ; ptr to data to write
        4,                      ; size of money (DWORD = 4 bytes)
        ADDR saveBytes,         ; place to store bytes written
        0                       ; not used

    ; close the file
    INVOKE CloseHandle, saveHandle

    mov  edx, OFFSET savedMsg
    call WriteString            ; print "Game saved!"
    call Crlf
    jmp  SaveDone

SaveError:
    mov  edx, OFFSET saveErrMsg
    call WriteString            ; print error message
    call Crlf

SaveDone:
    ret
SaveGame ENDP

; GetBet
; Asks the player how much to bet
; Bet must be at least 1 and not more than their money
; Keeps asking until the bet is good
GetBet PROC
BetTop:
    mov  edx, OFFSET betPrompt
    call WriteString       ; print "Enter your bet: $"
    call ReadDec           ; EAX = number the player typed

    cmp  eax, 0            ; bet of 0 (or not a number)?
    je   BadBet            ; yes -> ask again
    cmp  eax, money        ; bet more than they have?
    jg   BadBet            ; yes -> ask again

    mov  bet, eax          ; good bet -> save it
    ret

BadBet:
    mov  edx, OFFSET badBetMsg
    call WriteString       ; print the error
    call Crlf
    jmp  BetTop            ; ask again
GetBet ENDP
