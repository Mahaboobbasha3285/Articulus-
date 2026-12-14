#ifndef __glut_h__
#define __glut_h__
#include <string>
typedef unsigned int GLuint;
typedef int GLint;
typedef unsigned char GLubyte;
typedef float GLfloat;
#define GL_COLOR_BUFFER_BIT 0x00004000
#define GL_POINTS 0x0000
#define GL_LINE_LOOP 0x0002
#define GL_PROJECTION 0x1701
#define GL_MODELVIEW 0x1700
#define GL_LIGHTING 0x0B50
#define GL_DEPTH_TEST 0x0B71
#define GL_POINT_SMOOTH 0x0B10
#define GL_LINE_SMOOTH 0x0B20
#define GL_BLEND 0x0BE2
#define GL_SRC_ALPHA 0x0302
#define GL_ONE_MINUS_SRC_ALPHA 0x0303
#define GLUT_LEFT_BUTTON 0
#define GLUT_DOWN 0
#define GLUT_UP 1
#define GLUT_RGBA 0
#define GLUT_DOUBLE 2
inline void glClear(unsigned int) {}
inline void glColor3ub(GLubyte,GLubyte,GLubyte) {}
inline void glBegin(unsigned int) {}
inline void glEnd() {}
inline void glVertex2f(float,float) {}
inline void glViewport(int,int,GLuint,GLuint) {}
inline void glMatrixMode(unsigned int) {}
inline void glLoadIdentity() {}
inline void gluOrtho2D(double,double,double,double) {}
inline void glDisable(unsigned int) {}
inline void glClearColor(float,float,float,float) {}
inline void glEnable(unsigned int) {}
inline void glPointSize(float) {}
inline void glLineWidth(float) {}
inline void glBlendFunc(unsigned int,unsigned int) {}
inline void glutSwapBuffers() {}
inline void glutPostRedisplay() {}
inline void glutInitWindowSize(int,int) {}
inline void glutInitDisplayMode(unsigned int) {}
inline int glutCreateWindow(const char*) { return 1; }
inline void glutDisplayFunc(void (*)()) {}
inline void glutReshapeFunc(void (*)(int,int)) {}
inline void glutKeyboardFunc(void (*)(unsigned char,int,int)) {}
inline void glutMouseFunc(void (*)(int,int,int,int)) {}
inline void glutMotionFunc(void (*)(int,int)) {}
#endif
