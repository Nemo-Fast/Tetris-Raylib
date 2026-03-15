#include "Game.h"
using namespace std;

enum class GameState//3 states of game HAVE FUN
{
    MainMenu,
    Playing,
    GameOver
};

void DrawGradientBackground(Color top, Color bottom)
{
    float height = (float)GetScreenHeight();
    for (int i = 0; i < height; i++)
    {
        float factor = i / height;//low at top higher g at bottom
        Color color;
		//RGB
        color.r = (unsigned char)(bottom.r * factor + top.r * (1.0f - factor));
        color.g = (unsigned char)(bottom.g * factor + top.g * (1.0f - factor));
        color.b = (unsigned char)(bottom.b * factor + top.b * (1.0f - factor));
        color.a = 255;
        DrawLine(0, i, GetScreenWidth(), i, color);
    }
}

int main()
{
	//make the window attarcitve and borderless
    SetConfigFlags(FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_TRANSPARENT);

    InitWindow(500, 620, "Tetris");
    InitAudioDevice();
    Music music = LoadMusicStream("2000.mp3");
    SetMusicVolume(music, 0.3f);
    PlayMusicStream(music);
    SetTargetFPS(60);

    Color gradientTop     = {58, 134, 255, 255};//blue
    Color gradientBottom  = {131, 56, 236, 255};//purple
    Color menuHighlight   = {255, 190, 11, 255};//yellow
    Color menuText        = {220, 220, 220, 255};//grey
    Color lightBlue       = {251, 86, 7, 150};//orange a lil transparent

    Game game;
    game.NewGhostPos();
    GameState state = GameState::MainMenu;
    int menuSelection = 0;

    while (!WindowShouldClose())
    {
        int key = GetKeyPressed();

        if (state == GameState::MainMenu)
        {
            if (key == KEY_DOWN)  menuSelection = (menuSelection + 1) % 3;
            else if (key == KEY_UP)  menuSelection = (menuSelection + 2) % 3;
            else if (key == KEY_ENTER)
            {
                if (menuSelection == 0)
                {
                    game.Reset();
                    state = GameState::Playing;
                }
                else if (menuSelection == 2)
                {
                    CloseWindow();
                    return 0;//highscore just for show
                }
            }
        }
        else if (state == GameState::Playing)
        {
            game.CheckForInput(key);
            if (HasHappened(game.ChangeSpeed()))
                game.MoveBlockDown();

            if (game.gameOver)
            {
                state = GameState::GameOver;
                menuSelection = 0;
            }
        }
        else if (state == GameState::GameOver)
        {
            if (key == KEY_DOWN)  menuSelection = (menuSelection + 1) % 3;
            else if (key == KEY_UP)  menuSelection = (menuSelection + 2) % 3;
            else if (key == KEY_ENTER)
            {
                if (menuSelection == 0)
                {
                    game.Reset();
                    state = GameState::Playing;
                }
                else if (menuSelection == 2)
                {
                    state = GameState::MainMenu;
                    menuSelection = 0;
                }//enter name for show
            }
        }

        UpdateMusicStream(music);

        BeginDrawing();
        DrawGradientBackground(gradientTop, gradientBottom);

        if (state == GameState::MainMenu)
        {
            const char* items[] = { "Play", "High Scores", "Exit" };
            int centerX = GetScreenWidth() / 2;
            int startY  = 200;
            int fontSize = 30;

            for (int i = 0; i < 3; i++)
            {
                Color c;//menu and selected option color change
                if (i == menuSelection)
                    c = menuHighlight;
                else
                    c = menuText;

                float offset;
                if (i == menuSelection)
                    offset = sinf(GetTime() * 4) * 5;//wobble
                else
                    offset = 0.0f;

                int textWidth = MeasureText(items[i], fontSize);
                DrawText(items[i],
                         centerX - textWidth/2 + offset,
                         startY + i * 50,
                         fontSize,
                         c);
            }
        }
        else if (state == GameState::Playing)
        {
            Font font = GetFontDefault();
			//twice cuz shadow of box
            DrawRectangleRounded({315, 10, 180, 65}, 0.3f, 6, (Color){0,0,0,100});
            DrawRectangleRounded({320, 55, 170, 60}, 0.3f, 6, lightBlue);
            DrawRectangleRounded({315, 120, 180, 65}, 0.3f, 6, (Color){0,0,0,100});
            DrawRectangleRounded({320, 165, 170, 60}, 0.3f, 6, lightBlue);
            DrawRectangleRounded({315, 230, 180, 65}, 0.3f, 6, (Color){0,0,0,100});
            DrawRectangleRounded({320, 275, 170, 60}, 0.3f, 6, lightBlue);
            DrawRectangleRounded({315, 340, 180, 230}, 0.3f, 6, (Color){0,0,0,100});
            DrawRectangleRounded({320, 385, 170, 180}, 0.3f, 6, lightBlue);

            //twice cuz shadow of text
            DrawTextEx(font, "Score", {367,17}, 38, 2, (Color){50,50,50,200});
            DrawTextEx(font, "Score", {365,15}, 38, 2, WHITE);
            DrawTextEx(font, "Level", {367,127}, 38, 2, (Color){50,50,50,200});
            DrawTextEx(font, "Level", {365,125}, 38, 2, WHITE);
            DrawTextEx(font, "Lines", {367,237}, 38, 2, (Color){50,50,50,200});
            DrawTextEx(font, "Lines", {365,235}, 38, 2, WHITE);
            DrawTextEx(font, "Next", {372,347}, 38, 2, (Color){50,50,50,200});
            DrawTextEx(font, "Next", {370,345}, 38, 2, WHITE);

            char buf[16];
            sprintf(buf, "%d", game.score);
            Vector2 sz = MeasureTextEx(font, buf, 38, 2);
            DrawTextEx(font, buf, {320 + (170 - sz.x)/2, 65}, 38, 2, WHITE);

            sprintf(buf, "%d", game.level);
            sz = MeasureTextEx(font, buf, 38, 2);
            DrawTextEx(font, buf, {320 + (170 - sz.x)/2, 175}, 38, 2, WHITE);

            sprintf(buf, "%d", game.TLines);
            sz = MeasureTextEx(font, buf, 38, 2);
            DrawTextEx(font, buf, {320 + (170 - sz.x)/2, 285}, 38, 2, WHITE);

            if (game.gameOver)
            {
                DrawTextEx(font, "GAME OVER", {320, 450}, 38, 2, WHITE);
            }

            game.Draw();
        }
        else if (state == GameState::GameOver)
        {
            const char* items[] = { "Try Again", "Enter Name", "Main Menu" };
            int centerX = GetScreenWidth() / 2;
            int startY  = 150;
            int gameOverSize = 50;
            int textW = MeasureText("GAME OVER", gameOverSize);

            DrawText("GAME OVER", centerX - textW/2 + 2, startY+2, gameOverSize, (Color){100,0,0,128});
            DrawText("GAME OVER", centerX - textW/2, startY, gameOverSize, RED);

            char scoreBuf[32];
            sprintf(scoreBuf, "SCORE: %d", game.score);
            int scoreW = MeasureText(scoreBuf, 30);
            DrawText(scoreBuf, centerX - scoreW/2, startY + 70, 30, ORANGE);

            for (int i = 0; i < 3; i++)
            {
                Color c;//color change
                if (i == menuSelection)
                    c = menuHighlight;
                else
                    c = (Color){255,150,100,255};

                float offset;
                if (i == menuSelection)
                    offset = sinf(GetTime() * 4) * 5;//wobble
                else
                    offset = 0.0f;

                int w = MeasureText(items[i], 30);
                DrawText(items[i],
                         centerX - w/2 + offset,
                         300 + i * 50,
                         30,
                         c);
            }
        }

        EndDrawing();
    }

    UnloadMusicStream(music);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
