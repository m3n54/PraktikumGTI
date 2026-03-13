#include <gl/glut.h>

void drawM(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    glLineWidth(5.0f);
    
    glBegin(GL_LINE_STRIP);
        glColor3f(1.0f, 1.0f, 1.0f);
        glVertex3f(-0.5f, -0.5f, 0.0f);
        glVertex3f(-0.5f,  0.5f, 0.0f);
        glVertex3f( 0.0f,  0.0f, 0.0f);
        glVertex3f( 0.5f,  0.5f, 0.0f);
        glVertex3f( 0.5f, -0.5f, 0.0f);
    glEnd();
    
    glFlush();
}

int main(int argc, char* argv[]) {
    glutInit(&argc, argv);
    glutInitWindowSize(640, 480);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA);
    glutCreateWindow("Huruf M - Tugas 1");
    glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
    glutDisplayFunc(drawM);
    glutMainLoop();
    return 0;
}
