#include <windows.h>
#include <stdio.h>
#include <GL/glut.h>

int colorState = 0; // TOGGLE COLOR
float objectTestOneX = 0.0f, objectTestOneY = 0.0f;
char symbol;

// ============== OBJECT FUNCTION ============== 
void ObjectTestOne() {
	glBegin(GL_POLYGON);
		switch (colorState) {
			case 0: 
				glColor3f(0.396f, 0.263f, 0.129f); // Dark Brown
				break;
			case 1:
				glColor3f(1.0f, 0.0f, 0.0f); // Red
				break;
			case 2:
				glColor3f(0.0f, 1.0f, 0.0f); // Green
				break;
			case 3:
				glColor3f(1.0f, 1.0f, 0.129f); // Yellow
				break;
		}

		
		glVertex2f(objectTestOneX + 5.0f, objectTestOneY + 5.0f);
		glVertex2f(objectTestOneX + 5.0f, objectTestOneY + 7.0f);
		glVertex2f(objectTestOneX + 7.0f, objectTestOneY + 7.0f);
		glVertex2f(objectTestOneX + 7.0f, objectTestOneY + 5.0f);
	glEnd();
}

void ObjectProgram() {
	ObjectTestOne();
}

// ============== KEYBOARD FUNCTION ==============
void keyboard(unsigned char key, int x, int y) {
	switch (key) {
		// TOGGLE OBJECT MOVEMENT
		case '1':
			symbol = '1';
			break;

		// DISABLE & RESET OBJECT POSITION
		case '0':
			symbol = '0'; 
			objectTestOneX = 0.0f;
			objectTestOneY = 0.0f;
			colorState = 0;
			break;

		// RESET POSITION OF AN OBJECT
		case 'r':
		case 'R':
			objectTestOneX = 0.0f;
			objectTestOneY = 0.0f;
			break;
	}

	if (symbol == '1') {
		switch (key) {
			// MOVEMENT OF AN OBJECT
			case 'a':
			case 'A':
				objectTestOneX -= 0.1f;
				break;
			case 'd':
			case 'D':
				objectTestOneX += 0.1f;
				break;
			case 'w':
			case 'W':
				objectTestOneY += 0.1f;
				break;
			case 's':
			case 'S':
				objectTestOneY -= 0.1f;
				break;
			
			// ADDITIONAL: TOGGLE COLOR
			case ' ':
				colorState = (colorState + 1) % 4;
				break;
		}
	}

	glutPostRedisplay();
}

// ============== ARROW KEYS FUNCTION ============== 
void specialKeys(int key, int x, int y) {
	if (symbol == '1') {
		switch (key) {
			case GLUT_KEY_LEFT:
				objectTestOneX -= 0.1f;
				break;
			case GLUT_KEY_RIGHT:
				objectTestOneX += 0.1f;
				break;
			case GLUT_KEY_UP:
				objectTestOneY += 0.1f;
				break;
			case GLUT_KEY_DOWN:
				objectTestOneY -= 0.1f;
				break;
		}
	}

	glutPostRedisplay();
}

// ============== DISPLAY FUNCTION ============== 
void display() {
	glClear(GL_COLOR_BUFFER_BIT); // Clean Screen before drawing
	glLoadIdentity(); // Reset Transformation
	glOrtho(0, 20, 0, 20, -1, 1); // Set 2D Orthographic projection

	// ----------- METHODS FOR OBJECT -----------
	ObjectProgram();

	glFlush();
}

// ============== MAIN FUNCTION ============== 
int main(int arg, char** argv) {
	glutInit(&arg, argv);
	glutInitDisplayMode(GLUT_SINGLE|GLUT_RGBA);
	glutInitWindowSize(800, 600); // Window Size
	glutInitWindowPosition(100, 100); // Window Position
	glutCreateWindow("Application");
	glutDisplayFunc(display);
	glutSpecialFunc(specialKeys); // Arrowing Keys Manipulation
	glutKeyboardFunc(keyboard); // Keyboard Keys Manipulation
	glClearColor(0.678f, 0.847, 0.902f, 1.0f); // Set background to Light Blue
	glutMainLoop();

	return 0;
}

// ADDITIONAL NOTES : KEYBOARD MANIPULATION
/*
void keyboardManipulation(unsigned char key, float* x, float* y) {
	switch (key) {
	case 'a':
	case 'A':
		*x -= 0.1f;
		break;
	case 'd':
	case 'D':
		*x += 0.1f;
		break;
	case 'w':
	case 'W':
		*y += 0.1f;
		break;
	case 's':
	case 'S':
		*y -= 0.1f;
		break;
	}
}

void keyboard(unsigned char key, int x, int y) {
	switch (key) {
		case '1':
			letter = '1';
			break;
	}

	switch (letter) {
		case '1':
			keyboardManipulation(key, &objectTestOneX, &objectTestOneY);
			break;
	}

	//if (letter == '1') {
	//	keyboardManipulation(key, &objectTestOneX, &objectTestOneY);
	//}

	glutPostRedisplay();
}
*/