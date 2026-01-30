        .h8300h
        .section .text
        .global _start
        .type   _start,@function
_start:                             ; ラベルの定義
        mov.l   #_stack,sp        ; スタックポインタの設定、シンボル参照
		;mov.l	#0xffff00,sp
        jsr     @_main              ; main()の呼び出し

1:
        bra     1b                  ; 無限ループ
