#include <GL/glut.h>
#include <stdlib.h>

static int shoulder = 0, elbow = 0, palm = 0;
static int fingerBase[5] = {0, 0, 0, 0, 0};
static int fingerUp[5] = {0, 0, 0, 0, 0};
static float fingerShift[5] = {0.0, 0.0, 0.0, 0.0, 0.0};
float camAngleX = 0.0, camAngleY = 0.0;

void init(void) {
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glShadeModel(GL_FLAT);
    glEnable(GL_DEPTH_TEST);
}

void drawFinger(int index, float zOffset) {
    glPushMatrix();
        glTranslatef(0.2 + fingerShift[index], 0.0, zOffset); 
        glRotatef((GLfloat)fingerBase[index], 0.0, 0.0, 1.0);
        glTranslatef(0.15, 0.0, 0.0);
        glPushMatrix();
            glScalef(0.3, 0.15, 0.1);
            glutWireCube(1.0);
        glPopMatrix();

        // Ruas atas jari
        glTranslatef(0.15, 0.0, 0.0);
        glRotatef((GLfloat)fingerUp[index], 0.0, 0.0, 1.0);
        glTranslatef(0.15, 0.0, 0.0);
        glPushMatrix();
            glScalef(0.3, 0.12, 0.1);
            glutWireCube(1.0);
        glPopMatrix();
    glPopMatrix();
}

// Fungsi pembantu khusus untuk menggambar jempol di samping
void drawThumb(int index, float tx, float ty, float tz, float ry) {
    glPushMatrix();
        glTranslatef(tx + fingerShift[index], ty, tz); 
        glRotatef(ry, 0.0, 1.0, 0.0); 
        glRotatef((GLfloat)fingerBase[index], 0.0, 0.0, 1.0); 
        glTranslatef(0.15, 0.0, 0.0);
        glPushMatrix();
            glScalef(0.3, 0.2, 0.15); // Jempol sedikit lebih tebal
            glutWireCube(1.0);
        glPopMatrix();

        // Ruas atas jempol
        glTranslatef(0.15, 0.0, 0.0);
        glRotatef((GLfloat)fingerUp[index], 0.0, 0.0, 1.0);
        glTranslatef(0.1, 0.0, 0.0);
        glPushMatrix();
            glScalef(0.2, 0.15, 0.15);
            glutWireCube(1.0);
        glPopMatrix();
    glPopMatrix();
}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glPushMatrix();
        // Kontrol Kamera
        glRotatef(camAngleX, 1.0, 0.0, 0.0);
        glRotatef(camAngleY, 0.0, 1.0, 0.0);

        // --- SHOULDER ---
        glTranslatef(-1.0, 0.0, 0.0);
        glRotatef((GLfloat)shoulder, 0.0, 0.0, 1.0);
        glTranslatef(1.0, 0.0, 0.0);
        glPushMatrix();
            glScalef(2.0, 0.5, 1.0); // Bahu lebih tebal
            glutWireCube(1.0);
        glPopMatrix();

        // --- ELBOW ---
        glTranslatef(1.0, 0.0, 0.0);
        glRotatef((GLfloat)elbow, 0.0, 0.0, 1.0);
        glTranslatef(0.8, 0.0, 0.0); // Setengah dari panjang lengan 1.6
        glPushMatrix();
            glScalef(1.6, 0.35, 0.8); // Lengan lebih kecil dari bahu
            glutWireCube(1.0);
        glPopMatrix();

        // --- PALM (Telapak Tangan) ---
        glTranslatef(0.8, 0.0, 0.0); // Dari tengah lengan ke pergelangan
        glRotatef((GLfloat)palm, 0.0, 0.0, 1.0);
        glTranslatef(0.2, 0.0, 0.0); // Setengah dari panjang telapak 0.4
        glPushMatrix();
            glScalef(0.4, 0.4, 0.8); // Telapak menyesuaikan lengan
            glutWireCube(1.0);
        glPopMatrix();

        // --- 5 JARI ---
        drawThumb(0, 0.0, -0.1, 0.4, -45.0); // Jempol di samping (X di pangkal telapak, Z di pinggir 0.4)
        drawFinger(1, 0.2);  // Telunjuk
        drawFinger(2, 0.0);  // Tengah
        drawFinger(3, -0.2); // Manis
        drawFinger(4, -0.4); // Kelingking

    glPopMatrix();
    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(65.0, (GLfloat)w / (GLfloat)h, 1.0, 20.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0.0, 0.0, -7.0);
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 's': shoulder = (shoulder + 5) % 360; break;
        case 'S': shoulder = (shoulder - 5) % 360; break;
        case 'e': elbow = (elbow + 5) % 360; break;
        case 'E': elbow = (elbow - 5) % 360; break;
        case 'p': palm = (palm + 5) % 90; break;
        case 'P': palm = (palm - 5) % 90; break;
        // Kontrol jari (contoh: angka 1-5 untuk ruas bawah)
        // Kontrol jari (z-b untuk rotasi maju, Z-B untuk mundur)
        case 'z': fingerBase[0] = (fingerBase[0] + 5) % 90; break;
        case 'Z': fingerBase[0] = (fingerBase[0] - 5) % 90; break;
        case 'x': fingerBase[1] = (fingerBase[1] + 5) % 90; break;
        case 'X': fingerBase[1] = (fingerBase[1] - 5) % 90; break;
        case 'c': fingerBase[2] = (fingerBase[2] + 5) % 90; break;
        case 'C': fingerBase[2] = (fingerBase[2] - 5) % 90; break;
        case 'v': fingerBase[3] = (fingerBase[3] + 5) % 90; break;
        case 'V': fingerBase[3] = (fingerBase[3] - 5) % 90; break;
        case 'b': fingerBase[4] = (fingerBase[4] + 5) % 90; break;
        case 'B': fingerBase[4] = (fingerBase[4] - 5) % 90; break;
        case 27: exit(0); break;
    }
    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    if (key == GLUT_KEY_UP) camAngleX -= 5.0;
    if (key == GLUT_KEY_DOWN) camAngleX += 5.0;
    if (key == GLUT_KEY_LEFT) camAngleY -= 5.0;
    if (key == GLUT_KEY_RIGHT) camAngleY += 5.0;
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Robot Hand with Fingers");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMainLoop();
    return 0;
}
