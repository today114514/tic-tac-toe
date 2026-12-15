# Tic-Tac-Toe

一个用 C11 编写的终端双人井字棋。X 先手，玩家轮流在 3×3 棋盘上落子；先连成一线者获胜，九格下满且无人获胜则为平局。

## 当前状态

交互驱动已经完成：棋盘显示、输入读取、回合切换、胜负与平局输出都在 `src/main.c` 中。以下三个函数仍是 `TODO`：

- `int place_mark(char board[9], int position, char mark);`
- `char check_winner(const char board[9]);`
- `int is_board_full(const char board[9]);`

在完成它们之前，脚手架可以编译，但功能测试会失败。完整的输入、返回值和边界行为约定写在各函数上方的注释中。

## 目录

```text
.github/workflows/ci.yml           Pull Request 的自动测试
.github/pull_request_template.md   PR 正文模板
.clang-format                      可选的代码格式配置
.gitignore
AGENTS.md                          维护者约定
README.md
src/main.c                         唯一的产品源文件，包含三个 TODO
tests/unit_tests.c                 直接调用三个函数的单元测试
tests/run_tests.py                 运行完整程序的端到端测试
```

## 提交

- 每个提交者从自己的 fork 建一条 `fix` 分支，向上游 `main` 提交 Pull Request。
- 一条分支可以包含多个 commit。
- PR 正文按模板简述改动范围即可；CI 会自动运行直接函数测试和端到端测试，验收使用 `main` 上的测试文件。
- CI 通过是验收依据。所有提交并列保留，不合并进 `main`；`main` 保持脚手架状态。
