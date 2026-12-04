.data
mainMenuMessage  BYTE "1-New Game / 2-Load Game / 3-Quit",0
prompt    BYTE "Type in your choice and hit enter key: ",0
enterName BYTE "Type in your name and hit enter key: ",0

choice DWORD ?
fileHandle DWORD ?
bytesRead DWORD ?
noSaveMsg BYTE "Cannot find saved game!",0
playerName BYTE 30 DUP(0)
filename BYTE 40 DUP(0)
money     SDWORD 0     ; player's money 


.code
main PROC
    call Randomize
Mainmenu:
    call Crlf
    mov edx,OFFSET mainMenuMessage
    call WriteString
    call Crlf
    mov edx,OFFSET prompt
    call WriteString

    call ReadInt
    mov choice,eax

    cmp choice, 1
    je NewGame
    cmp choice, 2
    je LoadGame
    cmp choice, 3
    je EndGame

    jmp Mainmenu

NewGame:
    mov edx, OFFSET enterName
    call WriteString

    mov edx,OFFSET playerName
    mov ecx,SIZEOF playerName
    call ReadString
    call BuildFileName
    
    mov money, 100

    call GameMenu

    jmp Mainmenu
LoadGame: 
    mov edx, OFFSET enterName
    call WriteString
    mov edx, OFFSET playerName
    mov ecx, SIZEOF playerName
    call ReadString
    call BuildFileName

    ; Open existing save file
    INVOKE CreateFile, ADDR filename, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0

    mov fileHandle, eax

    cmp eax, INVALID_HANDLE_VALUE
    je NoSavedGame

    ; Read saved money
    INVOKE ReadFile, fileHandle, ADDR money, 4, ADDR bytesRead, 0

    ; Close file
    INVOKE CloseHandle, fileHandle

    call GameMenu
    jmp Mainmenu 

NoSavedGame:
    mov edx, OFFSET noSaveMsg
    call WriteString
    call Crlf
    jmp Mainmenu

EndGame:
    call Crlf
    mov eax, lightGray
    call SetTextColor
    call WaitMsg
    exit
main ENDP

BuildFileName PROC
    mov esi, OFFSET playerName
    mov edi, OFFSET filename
    
    CopyName:
    mov al, [esi]
    mov [edi], al
    cmp al, 0
    je AddExtension

    inc esi
    inc edi
    jmp CopyName

    AddExtension:
    mov BYTE PTR [edi], '.'
    inc edi
    mov BYTE PTR [edi], 't'
    inc edi
    mov BYTE PTR [edi], 'x'
    inc edi
    mov BYTE PTR [edi], 't'
    inc edi
    mov BYTE PTR [edi], 0
ret
BuildFileName ENDP
