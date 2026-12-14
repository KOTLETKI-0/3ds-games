#include <3ds.h>
#include <citro2d.h>
#include <stdio.h>
#include <math.h>

#define COLOR(r,g,b) C2D_Color32(r,g,b,255)

static float px = 600.0f;
static float py = 450.0f;

static int collected = 0;

static const float cx[5] = {360, 820, 540, 940, 250};
static const float cy[5] = {300, 330, 650, 570, 700};

static bool taken[5] = {false};

static float sx(float x) {
    return 200.0f + x - px;
}

static float sy(float y) {
    return 120.0f + y - py;
}

static void tree(float x, float y)
{
    C2D_DrawRectSolid(
        sx(x)-3, sy(y)+5, 0.2f,
        6, 14, COLOR(115,75,42)
    );

    C2D_DrawCircleSolid(
        sx(x), sy(y), 0.1f,
        13, COLOR(28,95,48)
    );
}

static void house(float x, float y)
{
    C2D_DrawRectSolid(
        sx(x)-19, sy(y)-10, 0.3f,
        38, 28, COLOR(190,145,93)
    );

    C2D_DrawTriangle(
        sx(x)-24, sy(y)-10, COLOR(145,61,48),
        sx(x), sy(y)-29, COLOR(145,61,48),
        sx(x)+24, sy(y)-10, COLOR(145,61,48),
        0.25f
    );
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    gfxInitDefault();

    consoleInit(GFX_BOTTOM, NULL);

    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
    C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
    C2D_Prepare();

    C3D_RenderTarget *top =
        C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);

    printf("\x1b[1;1H FORTNITE ISLAND - 3DS");
    printf("\x1b[3;1H Circle Pad: move");
    printf("\x1b[4;1H A: collect crystal");
    printf("\x1b[5;1H START: exit");
    printf("\x1b[7;1H Crystals: 0 / 5");

    while (aptMainLoop())
    {
        hidScanInput();

        u32 down = hidKeysDown();

        if (down & KEY_START)
            break;

        circlePosition cp;
        hidCircleRead(&cp);

        px += ((float)cp.dx / 156.0f) * 3.0f;
        py -= ((float)cp.dy / 156.0f) * 3.0f;

        if (px < 40) px = 40;
        if (px > 1160) px = 1160;
        if (py < 40) py = 40;
        if (py > 860) py = 860;

        if (down & KEY_A)
        {
            for (int i = 0; i < 5; i++)
            {
                float dx = px - cx[i];
                float dy = py - cy[i];

                if (!taken[i] &&
                    dx*dx + dy*dy < 42.0f*42.0f)
                {
                    taken[i] = true;
                    collected++;
                }
            }

            printf(
                "\x1b[7;1H Crystals: %d / 5   ",
                collected
            );
        }

        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

        C2D_TargetClear(top, COLOR(55,145,205));
        C2D_SceneBegin(top);

        C2D_DrawCircleSolid(
            200,120,0.8f,185,
            COLOR(218,196,128)
        );

        C2D_DrawCircleSolid(
            200,120,0.7f,169,
            COLOR(65,155,83)
        );

        C2D_DrawCircleSolid(
            200,120,0.6f,126,
            COLOR(49,128,69)
        );

        tree(470,380);
        tree(510,520);
        tree(700,390);
        tree(750,520);
        tree(420,600);
        tree(860,450);
        tree(620,280);
        tree(330,470);
        tree(900,650);
        tree(560,720);
        tree(780,700);
        tree(1020,390);

        house(690,480);
        house(390,350);

        for (int i = 0; i < 5; i++)
        {
            float x = sx(cx[i]);
            float y = sy(cy[i]);

            if (!taken[i] &&
                x > -15 && x < 415 &&
                y > -15 && y < 255)
            {
                C2D_DrawCircleSolid(
                    x,y,0.05f,7,
                    COLOR(80,235,255)
                );
            }
        }

        C2D_DrawCircleSolid(
            200,120,0.0f,9,
            COLOR(255,255,255)
        );

        C2D_DrawCircleSolid(
            200,120,-0.01f,6,
            COLOR(45,105,235)
        );

        C3D_FrameEnd(0);
    }

    C2D_Fini();
    C3D_Fini();
    gfxExit();

    return 0;
}
