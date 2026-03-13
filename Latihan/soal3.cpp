#include <gl/glut.h>

void drawPixelM(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0f, 1.0f, 1.0f);

    glRectf(-0.6f, -0.5f, -0.5f, -0.4f);
    glRectf(-0.6f, -0.4f, -0.5f, -0.3f);
    glRectf(-0.6f, -0.3f, -0.5f, -0.2f);
    glRectf(-0.6f, -0.2f, -0.5f, -0.1f);
    glRectf(-0.6f, -0.1f, -0.5f,  0.0f);
    glRectf(-0.6f,  0.0f, -0.5f,  0.1f);
    glRectf(-0.6f,  0.1f, -0.5f,  0.2f);

    glRectf(-0.5f,  0.2f, -0.4f,  0.3f);
    glRectf(-0.4f,  0.1f, -0.3f,  0.2f);
    glRectf(-0.3f,  0.0f, -0.2f,  0.1f);
    glRectf(-0.2f,  0.1f, -0.1f,  0.2f);
    glRectf(-0.1f,  0.2f,  0.0f,  0.3f);

    glRectf(0.0f,  0.1f, 0.1f,  0.2f);
    glRectf(0.0f,  0.0f, 0.1f,  0.1f);
    glRectf(0.0f, -0.1f, 0.1f,  0.0f);
    glRectf(0.0f, -0.2f, 0.1f, -0.1f);
    glRectf(0.0f, -0.3f, 0.1f, -0.2f);
    glRectf(0.0f, -0.4f, 0.1f, -0.3f);
    glRectf(0.0f, -0.5f, 0.1f, -0.4f);

    glFlush();
}

int main(int argc, char* argv[]) {
    glutInit(&argc, argv);
    glutInitWindowSize(640, 480);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA);
    glutCreateWindow("Tugas 3 - Pixel Art Huruf M");
    
    glClearColor(0.0f, 0.0f, 0.5f, 1.0f); 
    
    glutDisplayFunc(drawPixelM);
    glutMainLoop();
    return 0;
}
