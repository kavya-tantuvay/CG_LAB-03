// 3D Hybrid Transformations
// Performs Translation, Scaling, Rotation, Reflection, Shearing using 4x4 homogeneous matrices.
#include<bits/stdc++.h>
#include <GL/freeglut.h>
#include <cmath>
#include <cstdio>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void setIdentity(float m[4][4]) {
    for (int r=0; r<4; ++r)
        for (int c=0; c<4; ++c)
            m[r][c] = (r == c ? 1.0f : 0.0f);
}

void copy4x4(const float a[4][4], float b[4][4]) {
    for (int r=0; r<4; ++r)
        for (int c=0; c<4; ++c)
            b[r][c] = a[r][c];
}

void multiply4x4(const float A[4][4], const float B[4][4], float R[4][4]) {
    float tmp[4][4] = {0};
    for (int r=0; r<4; ++r)
        for (int c=0; c<4; ++c)
            for (int k=0; k<4; ++k)
                tmp[r][c] += A[r][k] * B[k][c];
    copy4x4(tmp, R);
}

void transformPoint(const float M[4][4], const float in[4], float out[4]) {
    for (int i=0; i<4; ++i)
        out[i] = in[0]*M[0][i] + in[1]*M[1][i] + in[2]*M[2][i] + in[3]*M[3][i];
}

void makeTranslation(float tx, float ty, float tz, float T[4][4]) {
    setIdentity(T);
    T[3][0] = tx;  T[3][1] = ty;  T[3][2] = tz;
}
void makeScale(float sx, float sy, float sz, float S[4][4]) {
    setIdentity(S);
    S[0][0] = sx;  S[1][1] = sy;  S[2][2] = sz;
}
void makeRotateX(float deg, float R[4][4]) {
    float th = deg * (float)M_PI / 180.0f, c = cosf(th), s = sinf(th);
    setIdentity(R);
    R[1][1] =  c; R[1][2] = -s;
    R[2][1] =  s; R[2][2] =  c;
}
void makeRotateY(float deg, float R[4][4]) {
    float th = deg * (float)M_PI / 180.0f, c = cosf(th), s = sinf(th);
    setIdentity(R);
    R[0][0] =  c; R[0][2] =  s;
    R[2][0] = -s; R[2][2] =  c;
}
void makeRotateZ(float deg, float R[4][4]) {
    float th = deg * (float)M_PI / 180.0f, c = cosf(th), s = sinf(th);
    setIdentity(R);
    R[0][0] =  c; R[0][1] = -s;
    R[1][0] =  s; R[1][1] =  c;
}

void makeReflectX(float M[4][4]) { setIdentity(M); M[0][0] = -1; }
void makeReflectY(float M[4][4]) { setIdentity(M); M[1][1] = -1; }
void makeReflectZ(float M[4][4]) { setIdentity(M); M[2][2] = -1; }


void makeShear_XbyY(float k, float M[4][4]) { setIdentity(M); M[1][0] = k; }
void makeShear_XbyZ(float k, float M[4][4]) { setIdentity(M); M[2][0] = k; }
void makeShear_YbyX(float k, float M[4][4]) { setIdentity(M); M[0][1] = k; }
void makeShear_YbyZ(float k, float M[4][4]) { setIdentity(M); M[2][1] = k; }
void makeShear_ZbyX(float k, float M[4][4]) { setIdentity(M); M[0][2] = k; }
void makeShear_ZbyY(float k, float M[4][4]) { setIdentity(M); M[1][2] = k; }


float gTransform[4][4];

float cubeV[8][4] = {
    {-1, -1, -1, 1}, { 1, -1, -1, 1}, { 1,  1, -1, 1}, {-1,  1, -1, 1},
    {-1, -1,  1, 1}, { 1, -1,  1, 1}, { 1,  1,  1, 1}, {-1,  1,  1, 1}
};

int faces[6][4] = {
    {0,1,2,3}, // back  (z=-1)
    {4,5,6,7}, // front (z=+1)
    {0,1,5,4}, // bottom
    {3,2,6,7}, // top
    {1,2,6,5}, // right
    {0,3,7,4}  // left
};

void drawAxes(float L=2.0f) {
    glBegin(GL_LINES);
        // X (red)
        glColor3f(1,0,0); glVertex3f(0,0,0); glVertex3f(L,0,0);
        // Y (green)
        glColor3f(0,1,0); glVertex3f(0,0,0); glVertex3f(0,L,0);
        // Z (blue)
        glColor3f(0,0,1); glVertex3f(0,0,0); glVertex3f(0,0,L);
    glEnd();
}

void drawString(float x, float y, const char* s) {
    glRasterPos2f(x, y);
    while (*s) glutBitmapCharacter(GLUT_BITMAP_8_BY_13, *s++);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix(); glLoadIdentity(); glOrtho(-3, 3, -3, 3, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix(); glLoadIdentity();
        glColor3f(0,0,0);
        drawString(-2.9f, 2.6f, "Translate: W/S/A/D/Q/E  Rotate: I/K (X), J/L (Y), U/O (Z)  Scale: +/-  Non-uniform: X/x Y/y Z/z");
        drawString(-2.9f, 2.35f,"Reflect: 1(X) 2(Y) 3(Z)  Shear: 4,5,6,7,8,9  Reset: R  ESC: Exit");
    glPopMatrix();
    glMatrixMode(GL_PROJECTION); glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    // 3D camera
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, 1.0, 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(3.0, 3.0, 6.0,   0,0,0,   0,1,0);

    glEnable(GL_DEPTH_TEST);

    // Draw axes at world origin
    drawAxes(2.5f);

    // Transform and draw cube
    float vtx[8][4];
    for (int i=0; i<8; ++i)
        transformPoint(gTransform, cubeV[i], vtx[i]);

    // Solid faces
    glBegin(GL_QUADS);
        for (int f=0; f<6; ++f) {
            // give each face a color
            switch (f) {
                case 0: glColor3f(0.9f,0.3f,0.3f); break;
                case 1: glColor3f(0.3f,0.9f,0.3f); break;
                case 2: glColor3f(0.3f,0.3f,0.9f); break;
                case 3: glColor3f(0.9f,0.9f,0.3f); break;
                case 4: glColor3f(0.3f,0.9f,0.9f); break;
                case 5: glColor3f(0.9f,0.3f,0.9f); break;
            }
            for (int j=0; j<4; ++j) {
                int idx = faces[f][j];
                glVertex3f(vtx[idx][0], vtx[idx][1], vtx[idx][2]);
            }
        }
    glEnd();

    // Wireframe overlay
    glColor3f(0,0,0);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glBegin(GL_QUADS);
        for (int f=0; f<6; ++f)
            for (int j=0; j<4; ++j) {
                int idx = faces[f][j];
                glVertex3f(vtx[idx][0], vtx[idx][1], vtx[idx][2]);
            }
    glEnd();
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glFlush();
}

void applyAndRedraw(const float Mnew[4][4]) {
    // gTransform = gTransform * Mnew  (row-vector; newest op is applied last)
    float tmp[4][4];
    multiply4x4(gTransform, Mnew, tmp);
    copy4x4(tmp, gTransform);
    glutPostRedisplay();
}

void keyboard(unsigned char key, int, int) {
    const float t = 0.2f;      // translation step
    const float sUp = 1.1f;    // scale up
    const float sDn = 0.9f;    // scale down
    const float ang = 10.0f;   // rotation step (deg)
    const float k = 0.2f;      // shear factor

    float M[4][4];

    switch (key) {
        // Translation
        case 'w': makeTranslation(0, +t, 0, M); applyAndRedraw(M); break;
        case 's': makeTranslation(0, -t, 0, M); applyAndRedraw(M); break;
        case 'a': makeTranslation(-t, 0, 0, M); applyAndRedraw(M); break;
        case 'd': makeTranslation(+t, 0, 0, M); applyAndRedraw(M); break;
        case 'q': makeTranslation(0, 0, +t, M); applyAndRedraw(M); break;
        case 'e': makeTranslation(0, 0, -t, M); applyAndRedraw(M); break;

        // Uniform scaling
        case '+': makeScale(sUp, sUp, sUp, M); applyAndRedraw(M); break;
        case '-': makeScale(sDn, sDn, sDn, M); applyAndRedraw(M); break;

        // Non-uniform scaling
        case 'X': makeScale(1.1f, 1.0f, 1.0f, M); applyAndRedraw(M); break;
        case 'x': makeScale(0.9f, 1.0f, 1.0f, M); applyAndRedraw(M); break;
        case 'Y': makeScale(1.0f, 1.1f, 1.0f, M); applyAndRedraw(M); break;
        case 'y': makeScale(1.0f, 0.9f, 1.0f, M); applyAndRedraw(M); break;
        case 'Z': makeScale(1.0f, 1.0f, 1.1f, M); applyAndRedraw(M); break;
        case 'z': makeScale(1.0f, 1.0f, 0.9f, M); applyAndRedraw(M); break;

        // Rotation about axes
        case 'i': makeRotateX(+ang, M); applyAndRedraw(M); break;
        case 'k': makeRotateX(-ang, M); applyAndRedraw(M); break;
        case 'j': makeRotateY(+ang, M); applyAndRedraw(M); break;
        case 'l': makeRotateY(-ang, M); applyAndRedraw(M); break;
        case 'u': makeRotateZ(+ang, M); applyAndRedraw(M); break;
        case 'o': makeRotateZ(-ang, M); applyAndRedraw(M); break;

        // Reflections
        case '1': makeReflectX(M); applyAndRedraw(M); break; // reflect across YZ plane
        case '2': makeReflectY(M); applyAndRedraw(M); break; // reflect across XZ plane
        case '3': makeReflectZ(M); applyAndRedraw(M); break; // reflect across XY plane

        // Shears
        case '4': makeShear_XbyY(k, M); applyAndRedraw(M); break; // x' = x + k*y
        case '5': makeShear_XbyZ(k, M); applyAndRedraw(M); break; // x' = x + k*z
        case '6': makeShear_YbyX(k, M); applyAndRedraw(M); break; // y' = y + k*x
        case '7': makeShear_YbyZ(k, M); applyAndRedraw(M); break; // y' = y + k*z
        case '8': makeShear_ZbyX(k, M); applyAndRedraw(M); break; // z' = z + k*x
        case '9': makeShear_ZbyY(k, M); applyAndRedraw(M); break; // z' = z + k*y

        // Reset
        case 'r':
        case 'R':
            setIdentity(gTransform);
            glutPostRedisplay();
            break;

        // Exit
        case 27: // ESC
            std::exit(0);
            break;
    }
}

void initGL() {
    glClearColor(1,1,1,1);
    glEnable(GL_DEPTH_TEST);
    setIdentity(gTransform);
}

void reshape(int w, int h) {
    glViewport(0,0,w,h);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("3D Hybrid Transformations - OpenGL + FreeGLUT (C++)");

    initGL();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutReshapeFunc(reshape);

    glutMainLoop();
    return 0;
}
