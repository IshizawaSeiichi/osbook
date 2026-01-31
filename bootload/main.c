#include "defines.h"
#include "serial.h"
#include "lib.h"
#include "xmodem.h"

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
 /*
  * ダンプ出力用のサービス関数
  * 指定されたメモリ領域を16進ダンプする
  */
static int dump(char *buf, long size)
{
    long i;

    if (size < 0) {
        puts("no data.\n");
        return -1;
    }
    for (i = 0; i < size; i++) {
        putxval(buf[i], 2);
        if ((i & 0xf) == 15) {
            puts("\n");
        } else {
            if ((i & 0xf) == 7) puts(" ");
            puts(" ");
        }
    }
    puts("\n");

    return 0;
}

/* ウェイト用のサービス関数 */
static void wait()
{
    volatile long i;
    for (i = 0; i < 300000; i++)
        ;
}

int main(void)
{
    static char buf[16];
    static long size = -1;
    static unsigned char *loadbuf = NULL;
    extern int buffer_start;                /* リンカ・スクリプトで定義されているバッファ*/

    init();

    func(1, 2);
    puts("kzload (kozos boot loader) started.\n");

    /* コンソールからのコマンドに応じて動作する */
    while (1) {
        puts("kzload> ");   /* プロンプト表示 */
        gets(buf);          /* シリアルからのコマンド受信 */

        if (!strcmp(buf, "load")) {     /* XMODEMでのファイルダウンロード */
            loadbuf = (char *)(&buffer_start);
            size = xmodem_recv(loadbuf);
            wait();         /* 転送アプリが終了し端末アプリに制御が戻るまで待ち合わせる */
            if (size < 0) {
                puts("\nXMODEM receive error!\n");
            } else {
                puts("\nXMODEM receive succeeded.\n");
            }
        } else if (!strcmp(buf, "dump")) {      /* メモリの16進ダンプ出力 */
            puts("size: ");
            putxval(size, 0);
            puts("\n");
            dump(loadbuf, size);
        } else {
            puts("unknown.\n");
        }
    }

    return 0;
}
