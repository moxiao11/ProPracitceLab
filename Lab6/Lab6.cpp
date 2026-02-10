#include <iostream>
#include <vector>
#include <iomanip>
#include <ctime>
#include <cstdlib>
#include <algorithm>
#include <string>

using namespace std;

class Game2048 {
private:
    int board[4][4];
    int score;

    void addRandomTile() {
        vector<pair<int, int>> emptyTiles;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                if (board[i][j] == 0) emptyTiles.push_back({i, j});
            }
        }
        if (!emptyTiles.empty()) {
            int idx = rand() % emptyTiles.size();
            board[emptyTiles[idx].first][emptyTiles[idx].second] = (rand() % 10 == 0) ? 4 : 2;
        }
    }

    bool compressAndMerge(int row[4]) {
        // TODO: Step 1 - First Compression (Move everything to the left)

        // TODO: Step 2 - Merge adjacent equal tiles (e.g., [2, 2, 0, 0] -> [4, 0, 0, 0])
        // Hint: Don't forget to add the merged value to 'score'

        // TODO: Step 3 - Second Compression (Fill gaps created by Step 2)

        // TODO: Step 4 - Update the original row and set 'changed' flag
    }

public:
    Game2048() {
        srand(static_cast<unsigned int>(time(0)));
        clear();
    }

    void clear() {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                board[i][j] = 0;
        score = 0;
    }

    void inputBoard() {
        clear(); // 输入前先清空旧数据
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                cin >> board[i][j];
    }

    void draw() {
        cout << "\n-----------------------------" << endl;
        cout << "      Score: " << score << endl;
        cout << "-----------------------------" << endl;
        for (int i = 0; i < 4; ++i) {
            cout << "|";
            for (int j = 0; j < 4; ++j) {
                if (board[i][j] == 0) cout << "      |";
                else cout << setw(5) << board[i][j] << " |";
            }
            cout << "\n-----------------------------" << endl;
        }
    }

    bool move(char direction, bool addRandom = true) {
        bool changed = false;

        // TODO: Handle 'a' (Move Left)
        // Action: Process each row board[i] directly.

        // TODO: Handle 'd' (Move Right)
        // Action: Extract row -> Reverse -> compressAndMerge -> Reverse back -> Store.

        // TODO: Handle 'w' (Move Up)
        // Action: Extract column -> compressAndMerge -> Store back to column.

        // TODO: Handle 's' (Move Down)
        // Action: Extract column -> Reverse -> compressAndMerge -> Reverse back -> Store.


        if (changed && addRandom) addRandomTile();
        return changed;
    }

    void output() {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j)
                cout << board[i][j] << (j == 3 ? "" : " ");
            cout << endl;
        }
        cout << "Score: " << score << endl;
    }

    bool checkGameOver() {
        /* TODO: check whether the game is over or not*/

    }

    void gameStart() {
        clear();
        addRandomTile();
        addRandomTile();
    }
};

// --- 模式函数 ---

void play() {
    Game2048 game;
    game.gameStart(); // 初始化两个随机块
    char input;
    cout << "Welcome to 2048! (WASD move, Q quit)" << endl;
    game.draw();
    while (cin >> input) {
        if (tolower(input) == 'q') break;
        if (game.move(input, true)) { // 游戏模式开启随机生成
            game.draw();
            if (game.checkGameOver()) {
                cout << "GAME OVER!" << endl;
                break;
            }
        }
    }
}

void test() {
    Game2048 game;
    game.inputBoard();
    string ops;
    if (!(cin >> ops)) return;
    for (char c : ops) {
        game.move(c, false); // OJ模式关闭随机生成
    }
    game.output();
}

int main() {
    // 根据需要切换注释即可：
     play();  // 交互模式
    // test();  // OJ 模式
    return 0;
}