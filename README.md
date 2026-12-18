*This project has been created as part of the 42 curriculum by tsuyama.*

# get_next_line

## Description

The goal of this project is to implement a function that
reads a line from a file descriptor.

This project also aims to deepen the understanding of
static variables and dynamic memory allocation in C programming.

## Instructions
This project uses the `cc` command to compile the source files.
The compiler flags are specified as follows:

- `-Wall`: Enables common compiler warnings.
- `-Wextra`: Enables additional compiler warnings.
- `-Werror`: Treats compiler warnings as errors.
- `-D BUFFER_SIZE=n`: Defines the `BUFFER_SIZE` macro with the desired value.

If `BUFFER_SIZE` is not defined, the default value is 4096.

### Usage example

Run the following command in the project's root directory:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```
## Function Behavior

- Returns one line per function call.
- Includes the newline character (`\n`) if present.
- Returns `NULL` when there are no more lines to read or when an error occurs.
- The caller is responsible for freeing the returned string.

## Resources
- 関数内で寿命が尽きる変数 苦しんで覚える C言語 https://9cguide.appspot.com/12-01.html
- ヒープ領域とは？スタック領域との違いや具体的な管理方法を解説！https://it-trend.jp/development_tools/article/32-0041
- 【C言語】read関数の使い方、間違っていませんか？ https://progzakki.sanachan.com/program-lang/c/how-to-use-read/

### Use of AI
- Translating the README into English.
- Understanding static variables and memory management.
- Understanding heap memory and stack memory.