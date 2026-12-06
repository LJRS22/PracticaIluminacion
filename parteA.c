/* PARTE A - Ubica cada elemento
 * Luis Johansel Santana Robles - Computacion Grafica I (ISW-411)
 *
 * 1. initLuz() (una vez): los glEnable (LIGHTING, LIGHT0, DEPTH_TEST,
 *    COLOR_MATERIAL) y los glLightfv (posicion y difusa).
 *    display() (cada frame): glClear, gluLookAt, glColor3f y glutSolidSphere.
 * 2. OpenGL es una maquina de estados: calcula el color de cada vertice con el
 *    estado activo al dibujarlo. Si GL_LIGHTING se activa despues, esa figura
 *    ya se dibujo sin iluminacion (color plano).
 * 3. Sin GL_DEPTH_TEST no se compara la profundidad: se ve encima lo ultimo
 *    que se dibuja, y las caras de atras pueden tapar a las de adelante.
 * 4. El brillo lo controla GL_SPECULAR (junto con el GL_SPECULAR y el
 *    GL_SHININESS del material).
 */
#include <GL/glut.h>

void initLuz(void) {
    GLfloat posLuz[] = {4, 6, 5, 1};          /* w = 1: luz posicional */
    GLfloat difusa[] = {0.9f, 0.9f, 0.9f, 1};

    glEnable(GL_DEPTH_TEST);                  /* activa el z-buffer */
    glEnable(GL_LIGHTING);                    /* activa el calculo de luz */
    glEnable(GL_LIGHT0);                      /* enciende la luz 0 */
    glEnable(GL_COLOR_MATERIAL);              /* glColor3f define el material */
    glLightfv(GL_LIGHT0, GL_POSITION, posLuz);/* donde esta la luz */
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa); /* color principal de la luz */
}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); /* limpia color y profundidad */
    glLoadIdentity();                                   /* reinicia la matriz */
    gluLookAt(0, 2, 7, 0, 0, 0, 0, 1, 0);               /* coloca la camara */
    glColor3f(0.8f, 0.3f, 0.2f);                        /* color de la esfera */
    glutSolidSphere(1.0, 30, 30);                       /* dibuja (ya trae normales) */
    glutSwapBuffers();                                  /* muestra el frame */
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
    glutCreateWindow("Parte A");
    initLuz();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}
