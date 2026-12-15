
## SH-1/SH-2/SH-DSP 逆アセンブラ

- このプログラムは、日立（現ルネサス）SH-1/SH-2/SH-DSP のバイナリーコードから、アセンブリ・ソースコードを出力するものです
- 資料として、ルネサス社からダウンロード出来るソフトウェアーマニュアルを参照しています

[SH-1/SH-2/SH-DSP ソフトウェアマニュアル](
https://www.renesas.com/ja/document/mas/sh-1sh-2sh-dsp-software-manual?queryID=7d824ea9419c5ea379a727aa56826d11)


```
SH-1/SH-2/SH-DSP
ソフトウェアマニュアル
Rev.7.00 2005.01
ルネサス32ビットRISCマイクロコンピュータ　
SuperHTM RISC engineファミリ
```

### ディスプレースメント付きPC相対アドレッシングにおける補足 @(disp,PC)

- プログラムカウンタ（PC）は、２バイト毎に進みます
- 相対アドレッシングでは、PC に disp のオフセットが符号拡張されて加算されます
- 加算は、ワードアクセスの場合２倍、ロングワードアクセスの場合４倍されます
- PC はワード単位で進みますが、ロングワードアクセスの場合、４バイト単位になるようにアライメントが調整されます
- 下位２ビットを０にします

これらの情報は、


---

## コンパイル方法（Windows MSYS2 環境）

- ソースコードを取得したら、環境を用意してコンパイルして下さい
- MSYS2 のインストール後、必要なライブラリ、コマンドをインストールします
- コンソール環境（shell）は、使い易いように、自分で環境を整えて下さい
- MSYS2 素の状態では、最低限必要な物しかインストールされていないので、必要と思われる物を含めてあります
- MSYS2 をインストールすると、複数環境のバッチが含まれます
- clang64 の環境を起動して利用して下さい
- コンパイラは、clang64 を使います（C++20）を指定しています
- 説明では、Windows/MSYS2 環境を説明していますが、Mac-OS、Linux でも同じようにコンパイル出来ると思います
- このプログラムは、コンソールからのコマンドライン上で動作させる事を前提にしています
- コンソールから「make」と打てば、全てのソースをコンパイルしてリンクします
- この「Makefile」では、自動的に、従属規則を収集します、二回目以降はそれに従います
- 改造する場合などで、従属規則が崩れた場合、「make clean」を行い、収集した規則を削除します
- 内部的に、sed を使います
- Linux、MAC-OS でも問題なく動作すると思います
- 関連コード（ヘッダー）は、過去に実装した自分ユーティリティーが含まれます
- 元々、自分のプロジェクトで利用している物を抜き出して、このプロジェクトだけで完結するようにしています
- MSYS2/clang の Windows 環境では、ファイルのパスとして、日本語の依存コードを使用できる様に変換テーブルを内包しています

```shell
% pacman -S gcc
% pacman -S make
% pacman -S git
% pacman -S tar
% pacman -S zip
% pacman -S unzip
% pacman -S mingw-w64-clang-x86_64-clang
% make
mkdir -p release/; \
clang++ -MM -DDEPEND_ESCAPE -std=c++20 -O2 -DWIN32 -DNDEBUG   -I. main.cpp \
| sed 's/main\.o:/release\/main.o release\/main.d:/' > release/main.d ; \
[ -s release/main.d ] || rm -f release/main.d
mkdir -p release/; \
clang++ -MM -DDEPEND_ESCAPE -std=c++20 -O2 -DWIN32 -DNDEBUG   -I. file_io.cpp \
| sed 's/file_io\.o:/release\/file_io.o release\/file_io.d:/' > release/file_io.d ; \
[ -s release/file_io.d ] || rm -f release/file_io.d
mkdir -p release/; \
clang++ -c -std=c++20 -O2 -DWIN32 -DNDEBUG   -I. -Wall -Werror -Wno-unused-private-field -Wno-unused-variable -Wno-unused-function -Wno-unused-but-set-variable -Wno-vla-cxx-extension -Wno-deprecated-declarations  -o release/main.o main.cpp
mkdir -p release/; \
clang++ -c -std=c++20 -O2 -DWIN32 -DNDEBUG   -I. -Wall -Werror -Wno-unused-private-field -Wno-unused-variable -Wno-unused-function -Wno-unused-but-set-variable -Wno-vla-cxx-extension -Wno-deprecated-declarations  -o release/file_io.o file_io.cpp
clang++   release/main.o release/file_io.o     -o shxdis.exe
```

---

## 使い方

- コマンド単体で実行すると、簡単な HELP を表示します
- SH-1/SH-2/SH-DSP のバイナリーファイルを用意します（以下の例では、セガサターンの SH-2 バイナリ）
- 開始アドレスがある場合、明示的に指定します（指定しないと０番地からになります）
- どの CPU タイプなのかを指定します（指定しない場合、SH-1 とします）
- 出力するテキストの整形コードを指定します（指定しないと、TABコード 4 文字となります）
- 内部では、２パスで、処理しています
- 最初のパスで、ラベル情報（ブランチ先など）を収集します
- 最終パスで、ラベルを含めたリストを生成し、標準出力に送ります（通常のコマンドライン出力）

``` shell
% ./shxdis -2 -org 200000 -area W:200058,200133 TMOTION.SH2 > list.txt
% more list.txt
//-*- tab-width : 4 -*-
//
// SH-2 DisAssembler
// File name: 'TMOTION.SH2' (211280 bytes)
//
        .ORG    0x200000
        MOV.L   L200058,RF      // 200000: 0xDF15  @(84,PC),RF
        MOV     #-16,R1         // 200002: 0xE1F0
        EXTU.B  R1,R1           // 200004: 0x611C
        LDC     R1,SR           // 200006: 0x410E
        MOV.L   L200060,R0      // 200008: 0xD015  @(84,PC),R0
        MOV.L   L200066,R1      // 20000A: 0xD116  @(88,PC),R1
        MOV.L   L200074,R2      // 20000C: 0xD219  @(100,PC),R2
L20000E:
        MOV.L   @R0+,R3         // 20000E: 0x6306
        MOV.L   R3,@R1          // 200010: 0x2132
        ADD     #4,R1           // 200012: 0x7104
        CMP/HI  R1,R2           // 200014: 0x3216
        BT/S    L20000E         // 200016: 0x8DFA
        NOP                     // 200018: 0x0009
        MOV.L   L20005E,R0      // 20001A: 0xD010  @(64,PC),R0
        JMP     @R0             // 20001C: 0x402B
        NOP                     // 20001E: 0x0009
```

- ラベルは、Lxxxxxx のように表示します（表示は６桁ですが、開始アドレスが６桁以上では、そのように表示される）
- コメントは、// のように表示されます

### エリア情報の指定

- 出力を行い、データ領域として使われていると思われる領域を指定して、明示的にデータ領域として出力させます
- データ領域は、B:バイト、W:ワード（２バイト）、L:ロング（４バイト）、A:アスキー（１バイト）
- 領域は複数指定出来ます

---

## ライセンス

- MIT ライセンスとしています

Copyright (c) 2015,2026 Hiramatsu Kunihito
All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:
* Redistributions of source code must retain the above copyright notice, 
  this list of conditions and the following disclaimer.
* Redistributions in binary form must reproduce the above copyright notice, 
  this list of conditions and the following disclaimer in the documentation 
  and/or other materials provided with the distribution.
* Neither the name of the <organization> nor the　names of its contributors 
  may be used to endorse or promote products derived from this software 
  without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL <COPYRIGHT HOLDER> BE LIABLE FOR ANY
DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
