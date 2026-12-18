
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
- 相対アドレッシングでは、PC に disp のオフセットがゼロ拡張されて加算されます
- disp は、ワードアクセスの場合２倍、ロングワードアクセスの場合４倍されます
- PC はワード単位で進みますが、ロングワードアクセスの場合、４バイト単位になるようにアライメントが調整されます
- PC は下位２ビットを０にしてから、オフセットが加算されます（ソフトウェアーマニュアルに記載）

---

## コンパイル方法（Windows MSYS2 環境）

- ソースコードを取得したら、環境を用意してコンパイルして下さい
- MSYS2 のインストール後、アップデートを行い、必要なライブラリ、コマンドをインストールします
- コンソール環境（shell）は、使い易いように、自分で環境を整えて下さい（ネットに色々と情報があります）
- MSYS2 素の状態では、最低限必要な物しかインストールされていないので、以下の手順では、必要と思われる物を含めてあります
- MSYS2 をインストールすると、複数環境のバッチが含まれます
- clang64 の環境を起動して操作して下さい
- コンパイラは、clang64 を使います（C++20）を指定しています
- 説明では、Windows/MSYS2 環境を説明していますが、Mac-OS、Linux でも同じようにコンパイル出来ると思います
- このプログラムは、コンソールからのコマンドライン上で動作させる事を前提にしています
- コンソールから「make」と打てば、全てのソースをコンパイルしてリンクします
- この「Makefile」では、自動的に、従属規則を収集します、二回目以降はそれに従います
- 改造する場合などで、従属規則が崩れた場合、「make clean」を行い、収集した規則を削除します
- Makefile では、内部的に、sed を使います
- Linux、MAC-OS でも問題なく動作すると思います（確認はしていません）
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

```shell
% ./shxdis
SH-1/2/DSP DisAssembler Version 26.1219
Copyright (C) 2026 Hiramatsu Kunihito (hira@rvf-rc45.net)
usage:
shxdis [options] [input-file]

[options]:
    -1                        SH-1 (defalut)
    -2                        SH-2
    -dsp                      SH-DSP
    -t4                       TAB space 4 (default)
    -t8                       TAB space 8
    -ts                       Convert TAB codes to space codes
    -org address              Start address
    -area (BWLAS):org[,end]   Area zone (Byte/Word/Long/Ascii/Skip)
    --verbose                 Verbose output
```

- コマンド単体で実行すると、簡単な HELP を表示します
- SH-1/SH-2/SH-DSP のバイナリーファイルを用意します（以下の例では、セガサターンの SH-2 バイナリ）
- 開始アドレスがある場合、明示的に指定します（指定しないと０番地からになります）
- どの CPU タイプなのかを指定します（指定しない場合、SH-1 とします）
- 出力するテキストの整形コードを指定します（指定しないと、TAB スペース４文字となります）
- 内部では、２パスで、処理しています
- 最初のパスで、ラベル情報（ブランチ先など）を収集します
- 最終パスで、ラベルを含めたリストを生成し、標準出力に送ります（通常のコマンドライン出力）

``` shell
% ./shxdis -2 -org 200000 -area L:200054,200077 -area S:200080,23394F TMOTION.SH2 > boot.s
% more boot.s
//-*- tab-width : 4 -*-
//
// SH-2 DisAssembler
// File name: 'TMOTION.SH2' (211280 bytes)
// Version 26.1219
//
		.ORG	0x200000
		MOV.L	L200054,RF		// 200000: 0xDF15 "\xdf\x15"  @(84,PC),RF 0xAFFE0009
		MOV		#-16,R1			// 200002: 0xE1F0 "\xe1\xf0"
		EXTU.B	R1,R1			// 200004: 0x611C "a\x1c"
		LDC		R1,SR			// 200006: 0x410E "A\xe"
		MOV.L	L20005C,R0		// 200008: 0xD015 "\xd0\x15"  @(84,PC),R0 0x06010020
		MOV.L	L200064,R1		// 20000A: 0xD116 "\xd1\x16"  @(88,PC),R1 0x06010000
		MOV.L	L200070,R2		// 20000C: 0xD219 "\xd2\x19"  @(100,PC),R2 0x06031DF0
L20000E:
		MOV.L	@R0+,R3			// 20000E: 0x6306 "c\x6"
		MOV.L	R3,@R1			// 200010: 0x2132 "!2"
		ADD		#4,R1			// 200012: 0x7104 "q\x4"
		CMP/HI	R1,R2			// 200014: 0x3216 "2\x16"
		BT/S	L20000E			// 200016: 0x8DFA "\x8d\xfa"
		NOP						// 200018: 0x0009 "\0\t"
		MOV.L	L20005C,R0		// 20001A: 0xD010 "\xd0\x10"  @(64,PC),R0 0x06010020
		JMP		@R0				// 20001C: 0x402B "@+"
		NOP						// 20001E: 0x0009 "\0\t"
L200054:
		DC.L	0xAFFE0009		// 200054: 0xAFFE0009 "\xaf\xfe\0\t"
		DC.L	0x06043950		// 200058: 0x06043950 "\x6\x49P"
L20005C:
		DC.L	0x06010020		// 20005C: 0x06010020 "\x6\x1\0 "
		DC.L	0x00200000		// 200060: 0x00200000 "\0 \0\0"
L200064:
		DC.L	0x06010000		// 200064: 0x06010000 "\x6\x1\0\0"
L200068:
		DC.L	0x06010000		// 200068: 0x06010000 "\x6\x1\0\0"
		DC.L	0x06010134		// 20006C: 0x06010134 "\x6\x1\x14"
L200070:
		DC.L	0x06031DF0		// 200070: 0x06031DF0 "\x6\x3\x1d\xf0"
		DC.L	0x0604294D		// 200074: 0x0604294D "\x6\x4)M"
		DC.W	0x0000			// 200078: 0x0000 "\0\0"
		DC.W	0x0000			// 20007A: 0x0000 "\0\0"
		DC.W	0x0000			// 20007C: 0x0000 "\0\0"
		DC.W	0x0000			// 20007E: 0x0000 "\0\0"
```

- ラベルは、Lxxxxxx のように表示します（表示は６桁ですが、開始アドレスが６桁以上では、そのように表示されます）
- コメントは、// のように表示されます
- @(disp,PC) アドレッシング表示では、実際のアドレスをラベルとして登録、表示します
- @(disp,PC) アクセスでは、アクセス先の値をコメントに表示しています

### エリア情報の指定

- データ領域として使われていると思われる領域を指定して、明示的にデータ領域として出力させます
- データ領域は、B:バイト（１バイト）、W:ワード（２バイト）、L:ロング（４バイト）、A:アスキー（複数バイト）、S:スキップ（複数バイト）
- 領域は複数指定出来ます
- ASCII では、１行に最大１６文字まで表示します
- 領域の最後が奇数アドレスになった場合、ワード単位にアライメントされます

---

## ライセンス

- MIT ライセンスで配布しています

1) このソフトウェアを誰でも無償で無制限に扱って良い。ただし、著作権表示および本許諾表示をソフトウェアのすべての複製または重要な部分に記載しなければならない。
2) 作者または著作権者は、ソフトウェアに関してなんら責任を負わない。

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
