#include <3ds.h>
#include <citro3d.h>
#include <string.h>
#include <math.h>
#include "vshader_shbin.h"

#define CLEAR_COLOR 0x78BCEBFF
#define DISPLAY_TRANSFER_FLAGS (GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(0) | GX_TRANSFER_RAW_COPY(0) | GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8) | GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO))

typedef struct {
    float x, y, z;
    float r, g, b, a;
} Vertex;

static Vertex vertices[4096];
static int vertexCount;
static void *vbo;
static DVLB_s *shaderDvlb;
static shaderProgram_s program;
static int uProjection, uModelView;
static C3D_Mtx projection;
static float playerX = 0.0f;
static float playerZ = 4.0f;

static void addTri(
    float ax,float ay,float az, float ar,float ag,float ab,
    float bx,float by,float bz, float br,float bg,float bb,
    float cx,float cy,float cz, float cr,float cg,float cb)
{
    if (vertexCount + 3 > 4096) return;
    vertices[vertexCount++] = (Vertex){ax,ay,az,ar,ag,ab,1.0f};
    vertices[vertexCount++] = (Vertex){bx,by,bz,br,bg,bb,1.0f};
    vertices[vertexCount++] = (Vertex){cx,cy,cz,cr,cg,cb,1.0f};
}

static void addQuad(
    float x0,float y0,float z0, float x1,float y1,float z1,
    float x2,float y2,float z2, float x3,float y3,float z3,
    float r,float g,float b)
{
    addTri(x0,y0,z0,r,g,b, x1,y1,z1,r,g,b, x2,y2,z2,r,g,b);
    addTri(x0,y0,z0,r,g,b, x2,y2,z2,r,g,b, x3,y3,z3,r,g,b);
}

static void addBox(float x,float y,float z,float w,float h,float d,
                   float r,float g,float b)
{
    float x0=x-w/2, x1=x+w/2, y0=y, y1=y+h, z0=z-d/2, z1=z+d/2;
    addQuad(x0,y0,z1,x1,y0,z1,x1,y1,z1,x0,y1,z1,r,g,b);
    addQuad(x1,y0,z0,x0,y0,z0,x0,y1,z0,x1,y1,z0,r*.75f,g*.75f,b*.75f);
    addQuad(x0,y0,z0,x0,y0,z1,x0,y1,z1,x0,y1,z0,r*.85f,g*.85f,b*.85f);
    addQuad(x1,y0,z1,x1,y0,z0,x1,y1,z0,x1,y1,z1,r*.9f,g*.9f,b*.9f);
    addQuad(x0,y1,z1,x1,y1,z1,x1,y1,z0,x0,y1,z0,r*1.12f,g*1.12f,b*1.12f);
    addQuad(x0,y0,z0,x1,y0,z0,x1,y0,z1,x0,y0,z1,r*.65f,g*.65f,b*.65f);
}

static void addPyramid(float x,float y,float z,float s,float h,
                       float r,float g,float b)
{
    addTri(x-s,y,z-s,r,g,b, x+s,y,z-s,r,g,b, x,y+h,z,r*1.15f,g*1.15f,b*1.15f);
    addTri(x+s,y,z-s,r,g,b, x+s,y,z+s,r,g,b, x,y+h,z,r*1.15f,g*1.15f,b*1.15f);
    addTri(x+s,y,z+s,r*.8f,g*.8f,b*.8f, x-s,y,z+s,r*.8f,g*.8f,b*.8f, x,y+h,z,r,g,b);
    addTri(x-s,y,z+s,r*.8f,g*.8f,b*.8f, x-s,y,z-s,r*.8f,g*.8f,b*.8f, x,y+h,z,r,g,b);
}

static void buildScene(void)
{
    vertexCount = 0;

    /* Sea and island ground */
    addQuad(-30,-1.0f,-30, 30,-1.0f,-30, 30,-1.0f,30, -30,-1.0f,30,
            0.08f,0.38f,0.68f);
    addBox(0,-0.75f,0,22.0f,1.0f,22.0f,0.48f,0.31f,0.16f);
    addQuad(-10,0,-10, 10,0,-10, 10,0,10, -10,0,10,
            0.25f,0.58f,0.20f);

    /* Low-poly hills */
    addPyramid(-5,0,-4,3.0f,2.0f,0.20f,0.48f,0.18f);
    addPyramid(5,0,-5,2.5f,1.6f,0.24f,0.53f,0.19f);
    addPyramid(4,0,5,3.0f,1.8f,0.18f,0.43f,0.16f);

    /* Trees */
    const float trees[8][2] = {
        {-7,-6},{-6,3},{-4,7},{7,-7},
        {8,3},{-8,1},{5,7},{1,-8}
    };
    for (int i=0; i<8; i++) {
        float tx=trees[i][0], tz=trees[i][1];
        addBox(tx,0.0f,tz,0.35f,1.25f,0.35f,0.38f,0.20f,0.08f);
        addPyramid(tx,0.8f,tz,0.95f,2.2f,0.08f,0.38f,0.12f);
    }

    /* Small buildings */
    addBox(-4,0,-1,2.5f,1.7f,2.5f,0.72f,0.52f,0.30f);
    addPyramid(-4,1.7f,-1,1.7f,1.2f,0.55f,0.16f,0.12f);
    addBox(5,0,-1,2.5f,1.7f,2.5f,0.68f,0.58f,0.38f);
    addPyramid(5,1.7f,-1,1.7f,1.2f,0.35f,0.12f,0.10f);

    /* Simple blocky player avatar */
    addBox(playerX,0.05f,playerZ,0.72f,1.05f,0.48f,0.12f,0.25f,0.82f);
    addBox(playerX,1.10f,playerZ,0.52f,0.52f,0.52f,0.82f,0.65f,0.48f);
    addBox(playerX-0.20f,-0.45f,playerZ,0.20f,0.50f,0.24f,0.12f,0.12f,0.16f);
    addBox(playerX+0.20f,-0.45f,playerZ,0.20f,0.50f,0.24f,0.12f,0.12f,0.16f);
}

static void sceneInit(void)
{
    shaderDvlb = DVLB_ParseFile((u32*)vshader_shbin, vshader_shbin_size);
    shaderProgramInit(&program);
    shaderProgramSetVsh(&program, &shaderDvlb->DVLE[0]);
    C3D_BindProgram(&program);

    uProjection = shaderInstanceGetUniformLocation(program.vertexShader, "projection");
    uModelView = shaderInstanceGetUniformLocation(program.vertexShader, "modelView");

    C3D_AttrInfo *attrInfo = C3D_GetAttrInfo();
    AttrInfo_Init(attrInfo);
    AttrInfo_AddLoader(attrInfo, 0, GPU_FLOAT, 3);
    AttrInfo_AddLoader(attrInfo, 1, GPU_FLOAT, 4);

    C3D_TexEnv *env = C3D_GetTexEnv(0);
    C3D_TexEnvInit(env);
    C3D_TexEnvSrc(env, C3D_Both, GPU_PRIMARY_COLOR, 0, 0);
    C3D_TexEnvFunc(env, C3D_Both, GPU_REPLACE);

    Mtx_PerspTilt(&projection, C3D_AngleFromDegrees(55.0f),
                  C3D_AspectRatioTop, 0.1f, 100.0f, false);

    vbo = linearAlloc(sizeof(vertices));
}

static void sceneRender(void)
{
    C3D_Mtx view;
    Mtx_LookAt(&view,
        FVec4_New(playerX, 5.0f, playerZ + 8.0f, 1.0f),
        FVec4_New(playerX, 0.4f, playerZ, 1.0f),
        FVec4_New(0.0f, 1.0f, 0.0f, 0.0f),
        false);

    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uProjection, &projection);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uModelView, &view);

    buildScene();
    memcpy(vbo, vertices, vertexCount * sizeof(Vertex));
    GSPGPU_FlushDataCache(vbo, vertexCount * sizeof(Vertex));

    C3D_BufInfo *bufInfo = C3D_GetBufInfo();
    BufInfo_Init(bufInfo);
    BufInfo_Add(bufInfo, vbo, sizeof(Vertex), 2, 0x10);
    C3D_DrawArrays(GPU_TRIANGLES, 0, vertexCount);
}

static void sceneExit(void)
{
    linearFree(vbo);
    shaderProgramFree(&program);
    DVLB_Free(shaderDvlb);
}

int main(void)
{
    gfxInitDefault();
    consoleInit(GFX_BOTTOM, NULL);
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);

    C3D_RenderTarget *target = C3D_RenderTargetCreate(
        240, 400, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
    C3D_RenderTargetSetOutput(target, GFX_TOP, GFX_LEFT, DISPLAY_TRANSFER_FLAGS);

    sceneInit();

    printf("FORTNITE ISLAND - 3D\n");
    printf("--------------------\n");
    printf("Circle Pad: move\n");
    printf("START: exit\n");
    printf("\nLow-poly island test");

    while (aptMainLoop()) {
        hidScanInput();
        if (hidKeysDown() & KEY_START) break;

        circlePosition cp;
        hidCircleRead(&cp);
        playerX += ((float)cp.dx / 156.0f) * 0.10f;
        playerZ -= ((float)cp.dy / 156.0f) * 0.10f;

        if (playerX > 8.5f) playerX = 8.5f;
        if (playerX < -8.5f) playerX = -8.5f;
        if (playerZ > 8.5f) playerZ = 8.5f;
        if (playerZ < -8.5f) playerZ = -8.5f;

        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
        C3D_RenderTargetClear(target, C3D_CLEAR_ALL, CLEAR_COLOR, 0);
        C3D_FrameDrawOn(target);
        sceneRender();
        C3D_FrameEnd(0);
    }

    sceneExit();
    C3D_Fini();
    gfxExit();
    return 0;
}
