
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "../mml/mml_lib.h"

// 烏 - KARASU
// 夕暮れの空を羽ばたく烏
// まるごと祭2026

#define FRAMES 4
#define LOOPS 64
#define SPEED 250000

// 色の設定
#define K 235
#define A 103
#define B 139
#define C 175
#define D 217
#define E 223

// 背景のグラデーション
unsigned char sky[16] = {
    A,A,A,
    B,B,B,
    C,C,C,
    D,D,D,
    E,E,E,E
};

// 烏の羽ばたき（3種類）
char bird[3][16][17] = {
    // 1枚目：翼を上げる
    {
        "________________",
        "________________",
        "K______________K",
        "KK____________KK",
        "_KK__________KK_",
        "__KK________KK__",
        "___KK__KK__KK___",
        "____KKKKKKKK____",
        "_____KKKKKK_____",
        "_______KK_______",
        "________________",
        "________________",
        "________________",
        "________________",
        "________________",
        "________________",
    },

    // 2枚目：翼を広げる
    {
        "________________",
        "________________",
        "________________",
        "________________",
        "________________",
        "________________",
        "_______KK_______",
        "KKKKKKKKKKKKKKKK",
        "__KKKKKKKKKKKK__",
        "______KKKK______",
        "________________",
        "________________",
        "________________",
        "________________",
        "________________",
        "________________",
    },

    // 3枚目：翼を下げる
    {
        "________________",
        "________________",
        "________________",
        "________________",
        "________________",
        "_______KK_______",
        "______KKKK______",
        "_____KKKKKK_____",
        "____KK_KK_KK____",
        "___KK__KK__KK___",
        "__KK________KK__",
        "_KK__________KK_",
        "KK____________KK",
        "________________",
        "________________",
        "________________",
    },
};

// 羽ばたく順番
int motion[FRAMES] = {0, 1, 2, 1};

int main(void)
{
    // ① オリジナルテーマ曲「烏」
    char theme[] =
        "T120 @4 Q7 V4 O4 L8"

        // 前半：飛び立つ
        "D F+ A B A F+ E D"
        "E F+ A >D4 C+ <B A"

        // 徐々に盛り上がる
        "B B A F+ G A B >C+"
        "D4 C+ D E4 F+ E"

        // サビ：空を駆け抜ける
        "F+4 A F+ E D E F+"
        "E4 D C+ <B >D E F+"
        "A4 F+ E D E F+ A"

        // 最後：空の向こうへ
        "B A F+ E D2"
        ;

    // 音楽を作成して再生
    mml_to_wav(theme, "karasu.wav");
    system("afplay karasu.wav &");

    // ② アニメーションの準備
    static char buf[1 << 15];
    setvbuf(stdout, buf, _IOFBF, sizeof(buf));

    for (int k = 0; k < LOOPS; k++) {

        printf("\e[H\e[J\e[?7l");

        int z = motion[k % FRAMES];

        for (int y = 0; y < 16; y++) {
            for (int x = 0; x < 16; x++) {

                // 背景の色
                int a = sky[y];

                // 烏の部分を黒にする
                if (bird[z][y][x] == 'K') {
                    a = K;
                }

                printf("\e[48;5;%dm  \e[0m", a);
            }

            printf("\n");
        }

        fflush(stdout);
        usleep(SPEED);
    }

    // ターミナルの表示を元に戻す
    printf("\e[0m\e[?7h");
    fflush(stdout);

    return 0;
}
