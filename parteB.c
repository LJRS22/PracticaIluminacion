/* PARTE B - Configuracion de la luz
 * Luis Johansel Santana Robles - Computacion Grafica I (ISW-411)
 * Luz posicional blanca con punto de brillo sobre una esfera y un cubo.
 */
#include <GL/glut.h>

void initLuz(void) {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);                       /* (a) enciende la luz 0 */
    glEnable(GL_DEPTH_TEST);                   /* (b) z-buffer */

    GLfloat posLuz[]    = {4, 6, 5, 1};
    GLfloat difusa[]    = {0.9f, 0.9f, 0.9f, 1};
    GLfloat ambiente[]  = {0.2f, 0.2f, 0.2f, 1};
    GLfloat especular[] = {1, 1, 1, 1};

    glLightfv(GL_LIGHT0, GL_POSITION, posLuz);    /* (c) posicion */
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa);     /* (d) difusa */
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambiente);   /* (e) ambiente */
    glLightfv(GL_LIGHT0, GL_SPECULAR, especular); /* (f) especular */

    glEnable(GL_COLOR_MATERIAL);                  /* (g) glColor3f = material */
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    /* El material tiene especular negro por defecto: sin estas dos
       lineas no aparece el punto de brillo. */
    glMaterialfv(GL_FRONT, GL_SPECULAR, especular);
    glMaterialf(GL_FRONT, GL_SHININESS, 50.0f);
}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(0, 1, 7, 0, 0, 0, 0, 1, 0);

    glColor3f(0.8f, 0.3f, 0.2f);
    glutSolidSphere(1.3, 40, 40);

    glColor3f(0.2f, 0.5f, 0.8f);
    glPushMatrix();
    glTranslatef(3, 0, 0);
    glutSolidCube(1.3);
    glPopMatrix();

    glutSwapBuffers();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(55, (double)w / h, 0.1, 100);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Parte B");
    initLuz();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}
