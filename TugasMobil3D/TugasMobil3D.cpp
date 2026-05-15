#include <math.h>
#include <GL/glut.h>
#include <stdlib.h>

// Variabel untuk kontrol kamera (Materi Modul 5 & 6)
float angle = 0.0, deltaAngle = 0.0;
float x = 0.0f, y = 1.75f, z = 15.0f; // Posisi awal kamera
float lx = 0.0f, ly = 0.0f, lz = -1.0f; // Arah pandang
int deltaMove = 0;

// Fungsi untuk mengatur arah kamera (Modul 6)
void orientMe(float ang) {
    lx = sin(ang);
    lz = -cos(ang);
}

// Fungsi untuk menggerakkan posisi kamera (Modul 6)
void moveMeFlat(int i) {
    x = x + i * lx * 0.1;
    z = z + i * lz * 0.1;
}

// Fungsi menggambar kubus manual sebagai rangka (Modul 6)
void drawUnitCube() {
    glBegin(GL_QUADS);
    // Depan
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-0.5f, -0.5f, 0.5f); glVertex3f(0.5f, -0.5f, 0.5f);
    glVertex3f(0.5f, 0.5f, 0.5f); glVertex3f(-0.5f, 0.5f, 0.5f);
    // Belakang
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-0.5f, -0.5f, -0.5f); glVertex3f(-0.5f, 0.5f, -0.5f);
    glVertex3f(0.5f, 0.5f, -0.5f); glVertex3f(0.5f, -0.5f, -0.5f);
    // Atas
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-0.5f, 0.5f, -0.5f); glVertex3f(-0.5f, 0.5f, 0.5f);
    glVertex3f(0.5f, 0.5f, 0.5f); glVertex3f(0.5f, 0.5f, -0.5f);
    // Bawah
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(-0.5f, -0.5f, -0.5f); glVertex3f(0.5f, -0.5f, -0.5f);
    glVertex3f(0.5f, -0.5f, 0.5f); glVertex3f(-0.5f, -0.5f, 0.5f);
    // Kiri
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-0.5f, -0.5f, -0.5f); glVertex3f(-0.5f, -0.5f, 0.5f);
    glVertex3f(-0.5f, 0.5f, 0.5f); glVertex3f(-0.5f, 0.5f, -0.5f);
    // Kanan
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(0.5f, -0.5f, -0.5f); glVertex3f(0.5f, 0.5f, -0.5f);
    glVertex3f(0.5f, 0.5f, 0.5f); glVertex3f(0.5f, -0.5f, 0.5f);
    glEnd();
}

void drawCar() {
    // Body Mobil (Warna Kuning)
    glEnable(GL_COLOR_MATERIAL);
    glColor3f(1.0f, 1.0f, 0.0f); 
    
    // Bagian Bawah Body
    glPushMatrix();
    glScalef(4.0f, 1.0f, 2.0f);
    drawUnitCube();
    glPopMatrix();

    // Bagian Atas (Kabin)
    glPushMatrix();
    glTranslatef(-0.5f, 1.0f, 0.0f);
    glScalef(2.0f, 1.0f, 1.5f);
    drawUnitCube();
    glPopMatrix();

    // Roda (Warna Hitam)
    glColor3f(0.1f, 0.1f, 0.1f);
    GLUquadric *quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH); 
    float wheelPos[4][2] = {{1.2f, 0.9f}, {1.2f, -0.9f}, {-1.2f, 0.9f}, {-1.2f, -0.9f}};
    for(int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(wheelPos[i][0], -0.5f, wheelPos[i][1]);
        
        // Menggambar tabung (cylinder)
        // Pindahkan sedikit ke belakang agar silinder berada di tengah posisi roda
        glTranslatef(0, 0, -0.15f); 
        gluCylinder(quad, 0.4, 0.4, 0.3, 32, 1);
        
        // Penutup tabung (disk) depan
        gluDisk(quad, 0, 0.4, 32, 1);
        
        // Penutup tabung (disk) belakang
        glTranslatef(0, 0, 0.3f);
        gluDisk(quad, 0, 0.4, 32, 1);
        
        glPopMatrix();
    }
    gluDeleteQuadric(quad);
}

void drawGrid() {
    glColor3f(0.5, 0.5, 0.5);
    glBegin(GL_LINES);
    for (float i = -50; i <= 50; i += 2.0) {
        glVertex3f(i, -1.0, -50); glVertex3f(i, -1.0, 50);
        glVertex3f(-50, -1.0, i); glVertex3f(50, -1.0, i);
    }
    glEnd();
}

void display() {
    if (deltaMove) moveMeFlat(deltaMove);
    if (deltaAngle) {
        angle += deltaAngle;
        orientMe(angle);
    }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // Clear buffer (Modul 6) [cite: 302]
    glLoadIdentity();
    
    // Kamera (Modul 5) [cite: 168]
    gluLookAt(x, y, z, 
              x + lx, y + ly, z + lz, 
              0.0f, 1.0f, 0.0f);

    drawGrid();
    drawCar();

    glutSwapBuffers();
}

void setupLighting() {
    glEnable(GL_LIGHTING);   // Mengaktifkan Pencahayaan (Modul 6) [cite: 126]
    glEnable(GL_LIGHT0);
    glEnable(GL_DEPTH_TEST); // Mengaktifkan Depth Test (Modul 6) [cite: 123]

    GLfloat light_pos[] = {0.0f, 20.0f, 10.0f, 1.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);

    GLfloat ambient[] = {0.5f, 0.5f, 0.5f, 1.0f};
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
}

void pressKey(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_LEFT : deltaAngle = -0.02f; break;
        case GLUT_KEY_RIGHT: deltaAngle = 0.02f; break;
        case GLUT_KEY_UP   : deltaMove = 1; break;
        case GLUT_KEY_DOWN : deltaMove = -1; break;
    }
}

void releaseKey(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_LEFT : if (deltaAngle < 0.0f) deltaAngle = 0.0f; break;
        case GLUT_KEY_RIGHT: if (deltaAngle > 0.0f) deltaAngle = 0.0f; break;
        case GLUT_KEY_UP   : if (deltaMove > 0) deltaMove = 0; break;
        case GLUT_KEY_DOWN : if (deltaMove < 0) deltaMove = 0; break;
    }
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float ratio = 1.0f * w / h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glViewport(0, 0, w, h);
    gluPerspective(45, ratio, 0.1, 1000); // Proyeksi Perspektif [cite: 33]
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA); // Modul 6 [cite: 122, 393]
    glutInitWindowSize(800, 600);
    glutCreateWindow("Tugas Mobil 3D - Depth & Lighting");

    setupLighting();
    
    glutDisplayFunc(display);
    glutIdleFunc(display); 
    glutReshapeFunc(reshape);
    glutSpecialFunc(pressKey);    // Kontrol tombol ditekan [cite: 399]
    glutSpecialUpFunc(releaseKey); // Kontrol tombol dilepas [cite: 400]

    glutMainLoop();
    return 0;
}


