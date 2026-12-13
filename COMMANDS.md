 # Commands Cheat Sheet

  ## Open the project (from Windows)
  ```bash
  wsl                         # enter Linux from PowerShell / Windows Terminal
  cd ~/learning/orderbook     # go to the project folder
  code .                      # open VS Code here (WSL mode)
  ```

  ## Compile and run
  ```bash
  g++ -std=c++20 -Wall -Wextra -g main.cpp parser.cpp -o orderbook   # compile
  ./orderbook                                             # run
  ```
  - `-std=c++20` : use the C++20 standard
  - `-Wall -Wextra` : turn on compiler warnings (catches mistakes early)
  - `-g` : add debug info (needed for gdb)
  - `-o orderbook` : name of the output executable
  - Every new .cpp file will be added in the command. Headers (.h) are not included in it.

  ## Git
  ```bash
  git status                  # see what changed
  git add .                   # stage all changes
  git commit -m "message"     # save a snapshot with a message
  git log --oneline           # show commit history
  git diff                    # see unstaged changes line by line
  ```

  ## Handy Linux commands
  ```bash
  ls -la                      # list files (including hidden)
  pwd                         # show current folder
  cat COMMANDS.md             # print this file in the terminal
  clear                       # clear the terminal
  ```
