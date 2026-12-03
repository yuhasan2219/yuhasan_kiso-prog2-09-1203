
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "../mml/mml_lib.h"

// Sakura - 春の記憶
// ひらひら舞い落ちる桜と、儚い系の音楽

#define FRAMES 4
#define LOOPS 32
#define SPEED 375000

// 色の設定
#define _ 189
#define P 218
#define L 225
#define R 211
#define B 95
#define G 151

// _ ラベンダー（背景）
// P ピンク（桜）
// L 淡いピンク（桜の明るい部分）
// R 濃いピンク（舞い落ちる花びら）
// B 茶色（木の幹）
// G 淡い緑（地面）

unsigned char dot[16][16] = {
    {_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,P,P,P,P,_,_,_,_,_,_,_},
    {_,_,_,P,P,L,L,L,P,P,P,_,_,_,_,_},
    {_,_,P,P,L,L,L,L,L,L,P,P,_,_,_,_},
    {_,P,P,L,P,L,L,L,P,L,P,P,P,_,_,_},
    {_,P,L,L,L,L,L,L,L,L,L,L,P,P,_,_},
    {_,P,P,L,L,L,L,L,L,P,L,P,P,_,_,_},
    {_,_,P,P,L,P,P,L,P,P,P,_,_,_,_,_},
    {_,_,_,_,P,B,P,B,P,_,_,_,_,_,_,_},
    {_,_,_,_,_,B,B,B,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,B,B,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,B,B,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,_,B,B,_,_,_,_,_,_,_,_},
    {_,_,_,_,_,B,B,B,_,_,_,_,_,_,_,_},
    {_,_,_,_,B,B,B,B,B,_,_,_,_,_,_,_},
    {G,G,G,G,G,G,G,G,G,G,G,G,G,G,G,G},
};

// 花びらの位置（x, y）
int petals[4][4][2] = {
    {{12,8}, {2,10}, {10,12}, {14,5}},
    {{13,9}, {3,11}, {11,13}, {15,6}},
    {{12,10}, {2,12}, {12,14}, {14,7}},
    {{13,11}, {3,13}, {10,9}, {15,8}},
};

int main(void)
{
    // ① オリジナルテーマ曲「Sakura」
    char theme[] =
        "T90 @0 Q7 V4 O5 L8"
        "E4 G A B4 A G"
        "E4 D E G4 E D"
        "C4 E G A4 G E"
        "D4 E D C2"
        "R8"
        ;

    // 音楽を作成して再生
    mml_to_wav(theme, "sakura.wav");
    system("afplay sakura.wav &");

    // ② アニメーションの準備
    static char buf[1 << 15];
    setvbuf(stdout, buf, _IOFBF, sizeof(buf));

    for (int k = 0; k < LOOPS; k++) {

        printf("\e[H\e[J\e[?7l");

        int z = k % FRAMES;

        for (int y = 0; y < 16; y++) {
            for (int x = 0; x < 16; x++) {

                // 桜の木の色
                int a = dot[y][x];

                // 花びらの位置ならピンクにする
                for (int p = 0; p < 4; p++) {
                    if (x == petals[z][p][0] &&
                        y == petals[z][p][1]) {
                        a = R;
                    }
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
