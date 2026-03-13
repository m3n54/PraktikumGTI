#include <gl/glut.h>

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);

    glLineWidth(2.0f);
    glBegin(GL_LINE_STRIP);
        glColor3f(0.0f, 1.0f, 0.0f);
        glVertex2f(-0.9f, 0.6f);
        glVertex2f(-0.8f, 0.8f);
        glVertex2f(-0.7f, 0.6f);
        glVertex2f(-0.6f, 0.8f);
        glVertex2f(-0.5f, 0.6f);
    glEnd();

    glBegin(GL_LINE_LOOP);
        glColor3f(1.0f, 1.0f, 0.0f);
        glVertex2f(-0.2f, 0.6f);
        glVertex2f(-0.3f, 0.8f);
        glVertex2f(-0.1f, 0.9f);
        glVertex2f( 0.1f, 0.8f);
        glVertex2f( 0.0f, 0.6f);
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
        glColor3f(1.0f, 0.0f, 1.0f);
        glVertex2f(0.6f, 0.6f);
        glVertex2f(0.4f, 0.7f);
        glVertex2f(0.5f, 0.9f);
        glVertex2f(0.7f, 0.9f);
        glVertex2f(0.8f, 0.7f);
    glEnd();

    glBegin(GL_TRIANGLE_STRIP);
        glColor3f(0.0f, 1.0f, 1.0f);
        glVertex2f(-0.9f, 0.1f); glVertex2f(-0.85f, 0.3f);
        glVertex2f(-0.7f, 0.1f); glVertex2f(-0.65f, 0.3f);
        glVertex2f(-0.5f, 0.1f); glVertex2f(-0.45f, 0.3f);
    glEnd();

    glBegin(GL_QUADS);
        glColor3f(1.0f, 0.5f, 0.0f);
        // Kotak 1
        glVertex2f(-0.2f, 0.1f); glVertex2f(0.0f, 0.1f);
        glVertex2f(0.0f, 0.3f);  glVertex2f(-0.2f, 0.3f);
        glColor3f(1.0f, 1.0f, 1.0f); // Putih
        glVertex2f(0.1f, 0.1f);  glVertex2f(0.3f, 0.1f);
        glVertex2f(0.3f, 0.3f);  glVertex2f(0.1f, 0.3f);
    glEnd();

    glBegin(GL_QUAD_STRIP);
        glColor3f(0.8f, 0.8f, 0.8f);
        glVertex2f(0.5f, 0.1f); glVertex2f(0.5f, 0.2f);
        glVertex2f(0.7f, 0.2f); glVertex2f(0.7f, 0.3f);
        glVertex2f(0.9f, 0.3f); glVertex2f(0.9f, 0.4f);
    glEnd();

    glFlush(); 
}

int main(int argc, char* argv[]) {
    glutInit(&argc, argv);
    glutInitWindowSize(640, 480);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA);
    glutCreateWindow("Tugas 2 - Variasi Primitif");
    glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
