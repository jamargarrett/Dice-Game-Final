.data
die1Msg   BYTE "   Die #1: ", 0
die2Msg   BYTE "   Die #2: ", 0
totalMsg  BYTE "   TOTAL: ", 0

winMsg    BYTE "Winner!! New Total: $", 0
loseMsg   BYTE "Sorry, you lose!! New Total: $", 0

.data
pushMsg   BYTE "PUSH!! New Total: $", 0
brokeMsg  BYTE "You're Broke!", 0


die1      DWORD ?          ; first die
die2      DWORD ?          ; second die
total     DWORD ?          ; die1 + die2
money     SDWORD 0         ; player's money (Jamar sets to 100 or loads it)
brokeFlag DWORD 0          ; 1 = player is broke, 0 = still playing
.code
; ----------------------------------------------------------
; PlayRoll
; Rolls both dice, prints them, and stores the sum in total
; ----------------------------------------------------------
PlayRoll PROC
    ; roll die #1
    call RollDie
    mov  die1, eax
    mov  edx, OFFSET die1Msg
    call WriteString
    call WriteDec

    ; roll die #2
    call RollDie
    mov  die2, eax
    mov  edx, OFFSET die2Msg
    call WriteString
    call WriteDec

    ; add them up
    mov  eax, die1
    add  eax, die2
    mov  total, eax
    mov  edx, OFFSET totalMsg
    call WriteString
    call WriteDec
    call Crlf

    ret
PlayRoll ENDP

; ----------------------------------------------------------
; RollDie
; Gives back a random number 1-6 in EAX
; ----------------------------------------------------------
RollDie PROC
    mov  eax, 6
    call RandomRange
    inc  eax               ; add 1 so it's 1 to 6
    ret
RollDie ENDP

.code
; ----------------------------------------------------------
; CheckResult
; Looks at total and decides win / lose / push
; Updates money and prints the new total
; Sets brokeFlag to 1 if money hits $0
; ----------------------------------------------------------
CheckResult PROC
    mov  brokeFlag, 0      ; start by assuming not broke

    ; --- winning totals: 7 or 11 ---
    mov  eax, total
    cmp  eax, 7
    je   WinRoll
    cmp  eax, 11
    je   WinRoll

    ; --- losing totals: 2, 3, or 12 ---
    cmp  eax, 2
    je   LoseRoll
    cmp  eax, 3
    je   LoseRoll
    cmp  eax, 12
    je   LoseRoll

    ; --- anything else is a push ---
    mov  edx, OFFSET pushMsg
    call WriteString
    jmp  ShowTotal

WinRoll:
    add  money, 10         ; win $10
    mov  eax, green        ; green text
    call SetTextColor
    mov  edx, OFFSET winMsg
    call WriteString
    jmp  ShowTotal

LoseRoll:
    sub  money, 10         ; lose $10
    cmp  money, 0          ; did money go below 0?
    jge  PrintLose         ; no -> print the message
    mov  money, 0          ; yes -> don't let it go negative
PrintLose:
    mov  eax, red          ; red text
    call SetTextColor
    mov  edx, OFFSET loseMsg
    call WriteString

ShowTotal:
    mov  eax, money        ; print the new total
    call WriteDec
    call Crlf
    mov  eax, lightGray    ; set color back to normal
    call SetTextColor

    ; --- broke check ---
    cmp  money, 0          ; is money still above 0?
    jg   DoneCheck         ; yes -> keep playing
    mov  edx, OFFSET brokeMsg
    call WriteString
    call Crlf
    mov  brokeFlag, 1      ; tell GameMenu the player is broke

DoneCheck:
    ret
CheckResult ENDP
