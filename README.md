# Simple Hangman Game

for starting the game you will need:
- `sqlite3` installed.

Run the following commands in your terminal:
```sh
#install sqlite3
sudo apt install sqlite3
#create the database
sqlite3 hangman.db < setup.sql

#compile and run the game
source compile.sh
source run.sh
```

## How the game works
- You have 5 lives to find correct word, if not you lose.
- Every time you try a letter that its not in the right word,
you lose a live.
