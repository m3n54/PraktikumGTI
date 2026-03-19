#include <gl/glut.h>
#include <math.h>

float mobilX = -1.2f;   
float sudutRoda = 0.0f; 
float kecepatan = 0.008f; 
const float PI = 3.1415926535898;

void drawCircle(float r, int segmen, bool filled) {
    if (filled) glBegin(GL_POLYGON);
    else glBegin(GL_LINE_LOOP);
    
    for (int i = 0; i < segmen; i++) {
        float theta = 2.0f * PI * i / segmen;
        glVertex2f(r * cosf(theta), r * sinf(theta));
    }
    glEnd();
}

void drawSun() {
    glPushMatrix();
        glTranslatef(0.7f, 0.7f, 0.0f);
        
        // Inti Matahari (Kuning)
        glColor3f(1.0f, 1.0f, 0.0f); 
        drawCircle(0.12f, 30, true);

        // Garis-garis Sinar Matahari
        glColor3f(1.0f, 0.9f, 0.0f); 
        glLineWidth(2.0f);
        glBegin(GL_LINES); 
        for (int i = 0; i < 12; i++) {
            float angle = i * 2.0f * PI / 12;
            glVertex2f(0.14f * cosf(angle), 0.14f * sinf(angle));
            glVertex2f(0.22f * cosf(angle), 0.22f * sinf(angle));
        }
        glEnd();
    glPopMatrix();
}

void drawWheel() {
    // Ban Hitam
    glPushMatrix();
        glColor3f(0.0f, 0.0f, 0.0f); 
        drawCircle(0.08f, 20, true);
    glPopMatrix();

    // Simbol Plus (+) putih pada roda
    glPushMatrix();
        glRotatef(sudutRoda, 0.0f, 0.0f, 1.0f); 
        glColor3f(1.0f, 1.0f, 1.0f); 
        glLineWidth(2.0f);
        glBegin(GL_LINES);
            glVertex2f(-0.05f, 0.0f); glVertex2f(0.05f, 0.0f);
            glVertex2f(0.0f, -0.05f); glVertex2f(0.0f, 0.05f);
        glEnd();
    glPopMatrix();
}

void drawTree(float x, float y) {
    // Batang Pohon (Coklat)
    glColor3f(0.55f, 0.27f, 0.07f);
    glBegin(GL_QUADS);
        glVertex2f(x - 0.02f, y);
        glVertex2f(x + 0.02f, y);
        glVertex2f(x + 0.02f, y + 0.15f);
        glVertex2f(x - 0.02f, y + 0.15f);
    glEnd();

    // Daun Pohon (Hijau Tua)
    glColor3f(0.0f, 0.4f, 0.0f);
    glBegin(GL_TRIANGLES);
        glVertex2f(x - 0.08f, y + 0.15f);
        glVertex2f(x + 0.08f, y + 0.15f);
        glVertex2f(x, y + 0.35f);
    glEnd();
}

void drawScene() {
    drawSun();

    // Gunung Hijau
    glColor3f(0.1f, 0.5f, 0.1f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-1.0f, -0.4f); glVertex2f(-0.2f, -0.4f); glVertex2f(-0.6f, 0.3f);
        glVertex2f(-0.5f, -0.4f); glVertex2f(0.5f, -0.4f);  glVertex2f(0.0f, 0.4f);
    glEnd();

    //Pohon
    drawTree(-0.8f, -0.4f);
    drawTree(-0.4f, -0.4f);
    drawTree(0.2f, -0.4f);
    drawTree(0.7f, -0.4f);

    // Aspal Jalan
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(-1.0f, -0.4f); glVertex2f(1.0f, -0.4f);
        glVertex2f(1.0f, -0.8f);  glVertex2f(-1.0f, -0.8f);
    glEnd();

    // Garis Jalan Putus-Putus
    glColor3f(1.0f, 1.0f, 1.0f);
    for (float x = -0.9f; x <= 1.0f; x += 0.4f) {
        glBegin(GL_QUADS);
            glVertex2f(x, -0.58f); glVertex2f(x + 0.15f, -0.58f);
            glVertex2f(x + 0.15f, -0.62f); glVertex2f(x, -0.62f);
        glEnd();
    }

    //Mobil Pink
    glPushMatrix();
        glTranslatef(mobilX, -0.5f, 0.0f);    

        // Badan Utama (Pink)
        glColor3f(1.0f, 0.71f, 0.75f); 
        glBegin(GL_QUADS);
            glVertex2f(-0.35f, 0.0f); glVertex2f(0.35f, 0.0f);
            glVertex2f(0.35f, 0.15f); glVertex2f(-0.35f, 0.15f);
        glEnd();

        // Kabin Atas (Pink Tua)
        glColor3f(1.0f, 0.4f, 0.7f); 
        glBegin(GL_QUADS);
            glVertex2f(-0.2f, 0.15f); glVertex2f(0.15f, 0.15f);
            glVertex2f(0.1f, 0.3f);   glVertex2f(-0.15f, 0.3f);
        glEnd();

        // Jendela (Dibagi 2)
        glColor3f(0.9f, 0.95f, 1.0f);
        // Jendela 1 (Belakang)
        glBegin(GL_QUADS);
            glVertex2f(-0.13f, 0.18f); glVertex2f(-0.03f, 0.18f);
            glVertex2f(-0.03f, 0.27f);  glVertex2f(-0.11f, 0.27f);
        glEnd();
        // Jendela 2 (Depan)
        glBegin(GL_QUADS);
            glVertex2f(0.01f, 0.18f); glVertex2f(0.12f, 0.18f);
            glVertex2f(0.09f, 0.27f);  glVertex2f(0.01f, 0.27f);
        glEnd();

        // Roda Belakang
        glPushMatrix();
            glTranslatef(-0.2f, 0.0f, 0.0f);
            drawWheel();
        glPopMatrix();

        // Roda Depan
        glPushMatrix();
            glTranslatef(0.2f, 0.0f, 0.0f);
            drawWheel();
        glPopMatrix();
    glPopMatrix(); 
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawScene();
    glFlush();
}

void timer(int value) {
    mobilX += kecepatan;
    if (mobilX > 1.3f) mobilX = -1.3f; 

    sudutRoda -= 6.0f; 
    
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(800, 600);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutCreateWindow("Mobil Pink Menza - Praktikum GTI");
    
    glClearColor(0.53f, 0.81f, 0.98f, 1.0f);
    
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);

    glutDisplayFunc(display);
    glutTimerFunc(0, timer, 0);
    glutMainLoop();
    return 0;
}
