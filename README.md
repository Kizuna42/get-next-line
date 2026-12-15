# get_next_line

42 の課題 get_next_line の実装です。ファイルディスクリプタから 1 行ずつ読み込みます。

```c
int get_next_line(const int fd, char **line);
```

| 戻り値 | 意味 |
| --- | --- |
| `1` | 1 行読み込んだ（`*line` に改行を除いた行が入る） |
| `0` | EOF に到達した（`*line` に最後の行、なければ空文字列が入る） |
| `-1` | エラー（不正な fd、`line` が `NULL`、読み込み・メモリ確保の失敗など） |

`*line` は戻り値が 0 のときも呼び出し側で `free` してください。末尾に改行がないファイルでは、最後のテキストと EOF が一緒に返ります。必須版は1つの入力を最後まで読み、複数のファイルを交互に読むときはボーナス版を使います。

## 2つのファイルを交互に読む

```sh
cc -Wall -Wextra -Werror main_bonus.c get_next_line_bonus.c get_next_line_utils_bonus.c -o demo_bonus
./demo_bonus tests/files/trailing_nl.txt tests/files/no_trailing_nl.txt
```

出力は `入力番号|戻り値|本文` です。先頭は `1|1|line1`、`2|1|aaaaa` の順になります。片方が終わっても残りの入力は続けて読みます。

読み込み済みの領域は次の改行までの位置を覚え、再び読み込む直前に未処理の部分を先頭へ移します。長い行では必要な容量を段階的に確保し、連続する短い行では残り全体のコピーを繰り返しません。

## ファイル構成

| ファイル | 内容 |
| --- | --- |
| `get_next_line.c` / `get_next_line_utils.c` / `get_next_line.h` | 必須部分 |
| `get_next_line_bonus.c` / `get_next_line_utils_bonus.c` / `get_next_line_bonus.h` | ボーナス（複数 fd 対応。fd は `0` 以上 `MAX_FD`（既定 1024）未満） |
| `main_bonus.c` | ボーナスの動作確認用の簡易 main |
| `tests/` | 自動テスト |

## ビルド

`BUFFER_SIZE` はコンパイル時に指定します（未指定時は 42）。

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 your_main.c get_next_line.c get_next_line_utils.c
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main_bonus.c get_next_line_bonus.c get_next_line_utils_bonus.c
```

## テスト

```sh
./tests/run_tests.sh
```

必須・ボーナスの両方を複数の `BUFFER_SIZE`（1〜10000000）でビルドし、`tests/files/` の入力に対する出力を検証します。
Python 3 を使い、20万バイトの行、3万行の短い行、末尾に改行のない行が混在する入力も検査します。
valgrind がインストールされていればメモリリークも検査します（`NO_VALGRIND=1` で無効化）。
GitHub Actions では Norminette とこのテストを実行します。
