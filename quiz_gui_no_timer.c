/* GUI QUIZ GAME (raylib version) */

#include <stdio.h>    /* sprintf(), files */
#include <string.h>   /* strcpy() */
#include "raylib.h"   /* window, buttons, text and mouse */

/* ---------------- CONSTANTS ---------------- */
#define MAX_QUESTIONS   27     /* 3 categories x 3 difficulties x 3 questions */
#define OPTION_COUNT    4      /* options A, B, C, D */
#define QUESTION_LENGTH 160    /* max characters in a question */
#define OPTION_LENGTH   80     /* max characters in an option */

#define CAT_SCIENCE     1
#define CAT_COMPUTER    2
#define CAT_GENERAL     3
#define EASY            1
#define MEDIUM          2
#define HARD            3

#define HISTORY_FIELDS     3   /* one saved result = category, difficulty, score */
#define QUESTIONS_PER_QUIZ 3   /* one quiz = 3 questions */
#define MAX_RESULTS        500 /* most results we read from the file */
#define MAX_SHOWN          10  /* the results screen shows the latest 10 */
#define RESULTS_FILE    "results.txt"
#define HIGHSCORE_FILE  "highscores.txt"
#define WINDOW_WIDTH    1000
#define WINDOW_HEIGHT   600
/* screen numbers: only one screen is drawn at a time */
#define SCREEN_MENU        0
#define SCREEN_CATEGORY    1
#define SCREEN_DIFFICULTY  2
#define SCREEN_QUESTION    3
#define SCREEN_FINAL       4
#define SCREEN_RESULTS     5
#define SCREEN_HIGHSCORES  6

/* ---------------- GLOBAL VARIABLES ---------------- */
/* question bank: 5 parallel arrays, row i of each one is question i */
char questionText[MAX_QUESTIONS][QUESTION_LENGTH];
char options[MAX_QUESTIONS][OPTION_COUNT][OPTION_LENGTH];
int  correctOption[MAX_QUESTIONS];      /* 0=A 1=B 2=C 3=D */
int  questionCategory[MAX_QUESTIONS];   /* 1, 2 or 3 */
int  questionDifficulty[MAX_QUESTIONS]; /* 1, 2 or 3 */
int  totalQuestionsLoaded = 0;          /* how many rows are filled */

/* slot 0 is empty, so categoryNames[1] is "Science" */
char categoryNames[4][20]   = { "", "Science", "Computer", "General Knowledge" };
char difficultyNames[4][10] = { "", "Easy", "Medium", "Hard" };

int highScores[3][3];                  /* row = category - 1, column = difficulty - 1 */
int resultList[MAX_RESULTS][HISTORY_FIELDS]; /* previous results read from results.txt */
int resultCount = 0;

/* game state: must survive from one frame to the next, so it is global */
int currentScreen = SCREEN_MENU;
int exitGame = 0;                      /* 1 when Exit is clicked */
int chosenCategory = 1;
int chosenDifficulty = 1;
int quizQuestions[QUESTIONS_PER_QUIZ]; /* rows of the questions selected for this quiz */
int quizCount = 0;                     /* how many questions are in this quiz */
int currentQ = 0;                      /* 0, 1, 2 = which question we are on */
int quizScore = 0;                     /* +1 per correct answer */
int isNewHighScore = 0;                /* 1 if this quiz set a new record */



/* ---------------- QUESTION BANK ---------------- */
/* puts one question into the next empty row of the 5 arrays */
void addQuestion(const char *qText, const char *optA, const char *optB, const char *optC,
                 const char *optD, int correctIdx, int category, int difficulty) {
    int i = totalQuestionsLoaded;
    strcpy(questionText[i], qText);
    strcpy(options[i][0], optA);
    strcpy(options[i][1], optB);
    strcpy(options[i][2], optC);
    strcpy(options[i][3], optD);
    correctOption[i]      = correctIdx;
    questionCategory[i]   = category;
    questionDifficulty[i] = difficulty;
    totalQuestionsLoaded++;
}

/* adds all 27 questions (the 6th value is the correct option: 0=A 1=B 2=C 3=D) */
void loadQuestionBank(void) {
    /* Science - Easy */
    addQuestion("What planet is known as the Red Planet?", "Earth", "Mars", "Jupiter", "Venus", 1, CAT_SCIENCE, EASY);
    addQuestion("What gas do plants absorb from the air to make food?", "Oxygen", "Nitrogen", "Carbon Dioxide", "Hydrogen", 2, CAT_SCIENCE, EASY);
    addQuestion("What is the boiling point of water in Celsius?", "50", "90", "100", "120", 2, CAT_SCIENCE, EASY);
    /* Science - Medium */
    addQuestion("Which part of a human cell contains its genetic material?", "Mitochondria", "Nucleus", "Ribosome", "Cytoplasm", 1, CAT_SCIENCE, MEDIUM);
    addQuestion("What is the chemical symbol for Sodium?", "So", "Sd", "Na", "Ni", 2, CAT_SCIENCE, MEDIUM);
    addQuestion("Which law says force equals mass times acceleration?", "Newton's First Law", "Newton's Second Law", "Newton's Third Law", "Law of Gravitation", 1, CAT_SCIENCE, MEDIUM);
    /* Science - Hard */
    addQuestion("Which particle carries a negative electric charge?", "Proton", "Neutron", "Electron", "Positron", 2, CAT_SCIENCE, HARD);
    addQuestion("What is the SI unit of electrical resistance?", "Volt", "Ohm", "Ampere", "Watt", 1, CAT_SCIENCE, HARD);
    addQuestion("Which organelle produces energy (ATP) in a cell?", "Nucleus", "Ribosome", "Mitochondria", "Golgi body", 2, CAT_SCIENCE, HARD);
    /* Computer - Easy */
    addQuestion("What does CPU stand for?", "Central Process Unit", "Central Processing Unit", "Computer Personal Unit", "Central Processor Utility", 1, CAT_COMPUTER, EASY);
    addQuestion("Which of these is an input device?", "Monitor", "Printer", "Keyboard", "Speaker", 2, CAT_COMPUTER, EASY);
    addQuestion("What does RAM stand for?", "Random Access Memory", "Read Access Memory", "Run Access Memory", "Rapid Access Memory", 0, CAT_COMPUTER, EASY);
    /* Computer - Medium */
    addQuestion("Which language is primarily used for styling web pages?", "HTML", "CSS", "C++", "Python", 1, CAT_COMPUTER, MEDIUM);
    addQuestion("In C, which symbol is the address-of operator?", "*", "&", "#", "%", 1, CAT_COMPUTER, MEDIUM);
    addQuestion("Which data structure follows FIFO order?", "Stack", "Queue", "Tree", "Graph", 1, CAT_COMPUTER, MEDIUM);
    /* Computer - Hard */
    addQuestion("What is the time complexity of binary search?", "O(n)", "O(n^2)", "O(log n)", "O(1)", 2, CAT_COMPUTER, HARD);
    addQuestion("Which C keyword stops a variable from being modified?", "static", "const", "volatile", "register", 1, CAT_COMPUTER, HARD);
    addQuestion("In OOP, what do we call a class deriving from another?", "Encapsulation", "Polymorphism", "Inheritance", "Abstraction", 2, CAT_COMPUTER, HARD);
    /* General Knowledge - Easy */
    addQuestion("What is the capital of Pakistan?", "Karachi", "Lahore", "Islamabad", "Peshawar", 2, CAT_GENERAL, EASY);
    addQuestion("How many days are there in a leap year?", "364", "365", "366", "367", 2, CAT_GENERAL, EASY);
    addQuestion("Which is the largest ocean in the world?", "Atlantic", "Indian", "Arctic", "Pacific", 3, CAT_GENERAL, EASY);
    /* General Knowledge - Medium */
    addQuestion("Who is regarded as the founder of Pakistan?", "Allama Iqbal", "Liaquat Ali Khan", "Muhammad Ali Jinnah", "Sir Syed Ahmed Khan", 2, CAT_GENERAL, MEDIUM);
    addQuestion("Which river is traditionally the longest in the world?", "Amazon", "Nile", "Yangtze", "Indus", 1, CAT_GENERAL, MEDIUM);
    addQuestion("In which year did Pakistan gain independence?", "1945", "1946", "1947", "1948", 2, CAT_GENERAL, MEDIUM);
    /* General Knowledge - Hard */
    addQuestion("Which is the smallest country in the world by area?", "Monaco", "San Marino", "Vatican City", "Liechtenstein", 2, CAT_GENERAL, HARD);
    addQuestion("Who wrote the lyrics of Pakistan's national anthem?", "Faiz Ahmed Faiz", "Hafeez Jalandhari", "Allama Iqbal", "Ahmed Faraz", 1, CAT_GENERAL, HARD);
    addQuestion("The Great Wall of China defended against invaders from?", "South", "East", "North", "West", 2, CAT_GENERAL, HARD);
}



/* finds the rows matching the selected category and difficulty */
int findQuestions(int category, int difficulty, int found[]) {
    int i;
    int count = 0;

    for (i = 0; i < totalQuestionsLoaded; i++) {
        if (questionCategory[i] == category &&
            questionDifficulty[i] == difficulty &&
            count < QUESTIONS_PER_QUIZ) {
            found[count] = i;
            count++;
        }
    }

    return count;
}

/* ---------------- HIGH SCORES (highscores.txt: 3 lines of 3 numbers) ---------------- */
/* reads the 9 high scores; if the file does not exist they stay 0 */
void loadHighScores(void) {
    FILE *fp = fopen(HIGHSCORE_FILE, "r");
    int c, d;
    if (fp == NULL) return;
    for (c = 0; c < 3; c++) {
        for (d = 0; d < 3; d++) {
            fscanf(fp, "%d", &highScores[c][d]);
        }
    }
    fclose(fp);
}

/* writes all 9 high scores ("w" wipes the old file first) */
void saveHighScores(void) {
    FILE *fp = fopen(HIGHSCORE_FILE, "w");
    int c, d;
    if (fp == NULL) return;
    for (c = 0; c < 3; c++) {
        for (d = 0; d < 3; d++) {
            fprintf(fp, "%d ", highScores[c][d]);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
}

/* new record only if the score is HIGHER than the old one: returns 1, else 0 */
int checkHighScore(int category, int difficulty, int score) {
    if (score > highScores[category - 1][difficulty - 1]) {
        highScores[category - 1][difficulty - 1] = score;
        saveHighScores();
        return 1;
    }
    return 0;
}

/* ---------------- RESULTS (results.txt: one quiz per line) ---------------- */
/* adds one line "category difficulty score" ("a" keeps the old lines) */
void saveResult(int category, int difficulty, int score) {
    FILE *fp = fopen(RESULTS_FILE, "a");
    if (fp == NULL) return;
    fprintf(fp, "%d %d %d\n", category, difficulty, score);
    fclose(fp);
}

/* reads every saved result into resultList */
void loadResults(void) {
    FILE *fp = fopen(RESULTS_FILE, "r");
    int r;
    resultCount = 0;
    if (fp == NULL) return;                  /* no file yet: nothing to show */

    while (resultCount < MAX_RESULTS) {
        r = resultCount;
        if (fscanf(fp, "%d %d %d", &resultList[r][0], &resultList[r][1],
                   &resultList[r][2]) != HISTORY_FIELDS) {
            break;                           /* end of file */
        }

        /* keep the line only if its category and difficulty are 1-3 */
        if (resultList[r][0] >= 1 && resultList[r][0] <= 3 &&
            resultList[r][1] >= 1 && resultList[r][1] <= 3) {
            resultCount++;
        }
    }
    fclose(fp);
}

/* ---------------- DRAWING HELPERS ---------------- */
/* draws a button and returns 1 if it was clicked in this frame */
int drawButton(int x, int y, int w, int h, const char *text) {
    int mouseX = GetMouseX();
    int mouseY = GetMouseY();
    int textWidth = MeasureText(text, 24);
    DrawRectangle(x, y, w, h, SKYBLUE);
    DrawRectangleLines(x, y, w, h, DARKBLUE);
    DrawText(text, x + (w - textWidth) / 2, y + (h - 24) / 2, 24, DARKBLUE);
    if (mouseX >= x && mouseX <= x + w && mouseY >= y && mouseY <= y + h
        && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return 1;
    }
    return 0;
}

/* draws text in the middle of the window (left to right) */
void drawCenteredText(const char *text, int y, int size, Color color) {
    DrawText(text, (WINDOW_WIDTH - MeasureText(text, size)) / 2, y, size, color);
}

/* ---------------- QUIZ FLOW ---------------- */
/* called when a difficulty is clicked: finds the 3 questions and starts question 1 */
void startQuiz(void) {
    quizCount = findQuestions(chosenCategory, chosenDifficulty, quizQuestions);
    quizScore = 0;
    currentQ = 0;
    currentScreen = SCREEN_QUESTION;
}

/* chosen = 0..3 for A..D */
void answerQuestion(int chosen) {
    if (chosen == correctOption[quizQuestions[currentQ]]) {
        quizScore++;
    }

    currentQ++;

    if (currentQ < quizCount) {
        /* continue to the next question */
    } else {
        /* quiz over: save the result and move to the final screen */
        isNewHighScore = checkHighScore(chosenCategory, chosenDifficulty, quizScore);
        saveResult(chosenCategory, chosenDifficulty, quizScore);
        currentScreen = SCREEN_FINAL;
    }
}

/* ---------------- SCREENS (each draws one screen; buttons change currentScreen) ---------------- */
void drawMenuScreen(void) {
    drawCenteredText("QUIZ GAME", 50, 64, DARKBLUE);
    if (drawButton(350, 170, 300, 60, "Start Quiz") == 1) currentScreen = SCREEN_CATEGORY;
    if (drawButton(350, 250, 300, 60, "Previous Results") == 1) {
        loadResults();                       /* read the file once, when opening the screen */
        currentScreen = SCREEN_RESULTS;
    }
    if (drawButton(350, 330, 300, 60, "High Scores") == 1) currentScreen = SCREEN_HIGHSCORES;
    if (drawButton(350, 410, 300, 60, "Exit") == 1) exitGame = 1;
}

void drawCategoryScreen(void) {
    int c;
    drawCenteredText("Choose a Category", 50, 48, DARKBLUE);
    for (c = 1; c <= 3; c++) {
        if (drawButton(350, 150 + (c - 1) * 90, 300, 65, categoryNames[c]) == 1) {
            chosenCategory = c;
            currentScreen = SCREEN_DIFFICULTY;
        }
    }
    if (drawButton(350, 450, 300, 60, "Back") == 1) currentScreen = SCREEN_MENU;
}

void drawDifficultyScreen(void) {
    int d;
    drawCenteredText("Choose a Difficulty", 50, 48, DARKBLUE);
    drawCenteredText(categoryNames[chosenCategory], 110, 28, GRAY);
    for (d = 1; d <= 3; d++) {
        if (drawButton(350, 160 + (d - 1) * 90, 300, 65, difficultyNames[d]) == 1) {
            chosenDifficulty = d;
            startQuiz();
        }
    }
    if (drawButton(350, 450, 300, 60, "Back") == 1) currentScreen = SCREEN_CATEGORY;
}

/* displays one question and its four answer options */
void drawQuestionScreen(void) {
    int index = quizQuestions[currentQ];           /* row of this question in the bank */
    int j, x, y;
    char label[OPTION_LENGTH + 10];

    DrawText(TextFormat("%s - %s     Question %d of %d     Score: %d",
             categoryNames[chosenCategory], difficultyNames[chosenDifficulty],
             currentQ + 1, quizCount, quizScore), 40, 25, 24, DARKGRAY);
    DrawText(questionText[index], 40, 150, 24, BLACK);

    /* 4 option buttons in a 2 x 2 grid */
    for (j = 0; j < OPTION_COUNT; j++) {
        x = 40 + (j % 2) * 480;                    /* column 0 or 1 */
        y = 270 + (j / 2) * 110;                   /* row 0 or 1 */
        sprintf(label, "%c) %s", 'A' + j, options[index][j]);

        if (drawButton(x, y, 440, 85, label) == 1) {
            answerQuestion(j);
            return;                                /* answered: stop drawing this question */
        }
    }
}

void drawFinalScreen(void) {
    drawCenteredText("QUIZ FINISHED", 40, 56, DARKBLUE);
    drawCenteredText(TextFormat("%s - %s", categoryNames[chosenCategory],
                     difficultyNames[chosenDifficulty]), 140, 30, BLACK);
    drawCenteredText(TextFormat("Score: %d out of %d", quizScore, QUESTIONS_PER_QUIZ), 190, 30, BLACK);
    if (isNewHighScore == 1) {
        drawCenteredText("NEW HIGH SCORE!", 320, 40, ORANGE);
    } else {
        drawCenteredText(TextFormat("High score for this quiz is still %d",
                         highScores[chosenCategory - 1][chosenDifficulty - 1]), 325, 28, DARKGRAY);
    }
    drawCenteredText("Your result has been saved.", 400, 24, GRAY);
    if (drawButton(200, 480, 280, 60, "Play Again") == 1) currentScreen = SCREEN_CATEGORY;
    if (drawButton(520, 480, 280, 60, "Main Menu") == 1) currentScreen = SCREEN_MENU;
}

void drawHighScoreScreen(void) {
    int c, d;
    int columnX[3] = { 480, 620, 780 };            /* x position of Easy, Medium, Hard */
    drawCenteredText("HIGH SCORES", 40, 56, DARKBLUE);
    drawCenteredText("(each score is out of 3)", 110, 24, GRAY);
    DrawText("Category", 150, 170, 28, DARKBLUE);
    for (d = 0; d < 3; d++) {
        DrawText(difficultyNames[d + 1], columnX[d], 170, 28, DARKBLUE);
    }
    for (c = 0; c < 3; c++) {
        DrawText(categoryNames[c + 1], 150, 235 + c * 60, 28, BLACK);
        for (d = 0; d < 3; d++) {
            DrawText(TextFormat("%d", highScores[c][d]), columnX[d] + 15, 235 + c * 60, 28, BLACK);
        }
    }
    if (drawButton(350, 480, 300, 60, "Back to Menu") == 1) currentScreen = SCREEN_MENU;
}

void drawResultsScreen(void) {
    int i, y;
    int first = 0;                                 /* first result to show */
    drawCenteredText("PREVIOUS RESULTS", 25, 48, DARKBLUE);
    if (resultCount == 0) {
        drawCenteredText("No results saved yet. Play a quiz first!", 250, 30, DARKGRAY);
    } else {
        DrawText(TextFormat("Total quizzes played: %d", resultCount), 60, 475, 22, DARKGRAY);
    }
    if (resultCount > MAX_SHOWN) {
        first = resultCount - MAX_SHOWN;           /* skip the old ones: show the latest 10 */
    }
    for (i = first; i < resultCount; i++) {
        y = 100 + (i - first) * 36;
        DrawText(TextFormat("%d.  %s - %s", i + 1, categoryNames[resultList[i][0]],
                 difficultyNames[resultList[i][1]]), 60, y, 22, BLACK);
        DrawText(TextFormat("Score: %d / 3", resultList[i][2]), 600, y, 22, BLACK);
    }
    if (drawButton(350, 525, 300, 55, "Back to Menu") == 1) currentScreen = SCREEN_MENU;
}

/* ---------------- MAIN ---------------- */
int main(void) {
    loadQuestionBank();
    loadHighScores();
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "GUI Quiz Game");
    SetTargetFPS(60);                              /* redraw 60 times per second */
    /* main loop: one round = one frame, until the window is closed or Exit is clicked */
    while (WindowShouldClose() == 0 && exitGame == 0) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        if (currentScreen == SCREEN_MENU) drawMenuScreen();
        else if (currentScreen == SCREEN_CATEGORY) drawCategoryScreen();
        else if (currentScreen == SCREEN_DIFFICULTY) drawDifficultyScreen();
        else if (currentScreen == SCREEN_QUESTION) drawQuestionScreen();
        else if (currentScreen == SCREEN_FINAL) drawFinalScreen();
        else if (currentScreen == SCREEN_RESULTS) drawResultsScreen();
        else if (currentScreen == SCREEN_HIGHSCORES) drawHighScoreScreen();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
