#include "defines.h"
#include "serial.h"
#include "lib.h"

static int init(void)
{
    /* リンカ・スクリプトで定義しているシンボル */
    extern int erodata, data_start, edata, bss_start, ebss;

    /*
     * データ領域とBSS領域を初期化する、この処理以降出ないと、
     * グローバル変数が初期化されていないので注意
     */
    memcpy(&data_start, &erodata, (long)&edata - (long)&data_start);  /* 静的領域（データ領域、BSS領域）を初期化する */
    memset(&bss_start, 0, (long)&ebss - (long)&bss_start);

    serial_init(SERIAL_DEFAULT_DEVICE);     /* シリアルデバイスを初期化 */

    return 0;
}

int global_data = 0x10;             /* .dataセクションへ */
int global_bss;                  /* bssセクションへ*/
static int static_data = 0x20;      /* .dataセクションへ */
static int static_bss;              /* bssセクションへ */

static void printval(void)
{
    /* 各変数の値を表示する */
    puts("global_data = "); putxval(global_data, 0); puts("\n");
    puts("global_bss  = "); putxval(global_bss,  0); puts("\n");
    puts("static_data = "); putxval(static_data, 0); puts("\n");
    puts("static_bss  = "); putxval(static_bss,  0); puts("\n");
}

int main(void)
{
    serial_init(SERIAL_DEFAULT_DEVICE);     /* シリアルデバイスを初期化 */

    init();             /* 初期化関数を呼び出し */
    puts("Hello World!\n");

    putxval(0x10, 0);   puts("\n");
    putxval(0xffff, 0); puts("\n");
    /* 変数の値を書き換え、値を再度出力 */
    printval();
    puts("overwrite variables.\n");
    global_data = 0x20;
    global_bss  = 0x30;
    static_data = 0x40;
    static_bss  = 0x50;
    printval();

    while (1)
        ;

    return 0;
}
