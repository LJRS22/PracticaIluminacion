/* PARTE C - Normales a mano
 * Luis Johansel Santana Robles - Computacion Grafica I (ISW-411)
 *
 * Normal de la cara frontal: la cara mira hacia +Z, asi que la normal sale
 * hacia afuera en +Z. Como la cara esta inclinada (sube 2 y retrocede 1),
 * la perpendicular exacta es (0, 1, 2). GL_NORMALIZE la deja de longitud 1.
 * Las otras caras siguen la misma idea sobre su propio eje.
 */
#include <GL/glut.h>

float angulo = -20.0f;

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
    glEnable(GL_NORMALIZE);   /* normaliza las normales */
    GLfloat brillo[] = {0.25f, 0.25f, 0.25f, 1};
    glMaterialfv(GL_FRONT, GL_SPECULAR, brillo); /* menos brillo en caras planas */
}

void dibujarPiramide(void) {
    glBegin(GL_TRIANGLES);
        /* CARA FRONTAL (+Z) */
        glNormal3f(0, 1, 2);
        glVertex3f(0, 1, 0); glVertex3f(-1, -1, 1); glVertex3f(1, -1, 1);
        /* CARA DERECHA (+X) */
        glNormal3f(2, 1, 0);
        glVertex3f(0, 1, 0); glVertex3f(1, -1, 1); glVertex3f(1, -1, -1);
        /* CARA TRASERA (-Z) */
        glNormal3f(0, 1, -2);
        glVertex3f(0, 1, 0); glVertex3f(1, -1, -1); glVertex3f(-1, -1, -1);
        /* CARA IZQUIERDA (-X) */
        glNormal3f(-2, 1, 0);
        glVertex3f(0, 1, 0); glVertex3f(-1, -1, -1); glVertex3f(-1, -1, 1);
    glEnd();
}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(0, 1.5, 6, 0, 0, 0, 0, 1, 0);
    glRotatef(angulo, 0, 1, 0);       /* gira la piramide, la luz queda fija */
    glColor3f(0.9f, 0.7f, 0.2f);
    dibujarPiramide();
    glutSwapBuffers();
}

void animar(int v) {
    angulo += 0.8f;
    if (angulo >= 360) angulo -= 360;
    glutPostRedisplay();
    glutTimerFunc(16, animar, 0);     /* ~60 cuadros por segundo */
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45, (double)w / h, 0.1, 100);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Parte C");
    initLuz();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(16, animar, 0);
    glutMainLoop();
    return 0;
}
