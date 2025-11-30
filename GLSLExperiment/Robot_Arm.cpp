//Chương trình vẽ 1 hình lập phương đơn vị theo mô hình lập trình OpenGL hiện đại

#include "Angel.h"  /* Angel.h là file tự phát triển (tác giả Prof. Angel), có chứa cả khai báo includes glew và freeglut*/


// remember to prototype
void generateGeometry( void );
void initGPUBuffers( void );
void shaderSetup( void );
void display( void );
void keyboard( unsigned char key, int x, int y );


typedef vec4 point4;
typedef vec4 color4;

// Số các đỉnh của các tam giác
const int NumPoints = 36;

point4 points[NumPoints]; /* Danh sách các đỉnh của các tam giác cần vẽ*/
color4 colors[NumPoints]; /* Danh sách các màu tương ứng cho các đỉnh trên*/


point4 vertices[8]; /* Danh sách 8 đỉnh của hình lập phương*/
color4 vertex_colors[8]; /*Danh sách các màu tương ứng cho 8 đỉnh hình lập phương*/

GLuint program;

GLuint model_loc;
mat4 model;
GLuint view_loc;

GLuint projection_loc;
GLfloat l = -3.0, r = 3.0,
bot = -2.0, top = 2.0,
zNear = 7.5, zFar = 13.0;

void initCube()
{
	// Gán giá trị tọa độ vị trí cho các đỉnh của hình lập phương
	vertices[0] = point4(-0.5, -0.5, 0.5, 1.0);
	vertices[1] = point4(-0.5, 0.5, 0.5, 1.0);
	vertices[2] = point4(0.5, 0.5, 0.5, 1.0);
	vertices[3] = point4(0.5, -0.5, 0.5, 1.0);
	vertices[4] = point4(-0.5, -0.5, -0.5, 1.0);
	vertices[5] = point4(-0.5, 0.5, -0.5, 1.0);
	vertices[6] = point4(0.5, 0.5, -0.5, 1.0);
	vertices[7] = point4(0.5, -0.5, -0.5, 1.0);

	// Gán giá trị màu sắc cho các đỉnh của hình lập phương	
	vertex_colors[0] = color4(0.0, 0.0, 0.0, 1.0); // black
	vertex_colors[1] = color4(1.0, 0.0, 0.0, 1.0); // red
	vertex_colors[2] = color4(1.0, 1.0, 0.0, 1.0); // yellow
	vertex_colors[3] = color4(0.0, 1.0, 0.0, 1.0); // green
	vertex_colors[4] = color4(0.0, 0.0, 1.0, 1.0); // blue
	vertex_colors[5] = color4(1.0, 0.0, 1.0, 1.0); // magenta
	vertex_colors[6] = color4(1.0, 1.0, 1.0, 1.0); // white
	vertex_colors[7] = color4(0.0, 1.0, 1.0, 1.0); // cyan
}
int Index = 0;
void quad(int a, int b, int c, int d)  /*Tạo một mặt hình lập phương = 2 tam giác, gán màu cho mỗi đỉnh tương ứng trong mảng colors*/
{
	colors[Index] = vertex_colors[a]; points[Index] = vertices[a]; Index++;
	colors[Index] = vertex_colors[b]; points[Index] = vertices[b]; Index++;
	colors[Index] = vertex_colors[c]; points[Index] = vertices[c]; Index++;
	colors[Index] = vertex_colors[a]; points[Index] = vertices[a]; Index++;
	colors[Index] = vertex_colors[c]; points[Index] = vertices[c]; Index++;
	colors[Index] = vertex_colors[d]; points[Index] = vertices[d]; Index++;
}
void makeColorCube(void)  /* Sinh ra 12 tam giác: 36 đỉnh, 36 màu*/

{
	quad(1, 0, 3, 2);
	quad(2, 3, 7, 6);
	quad(3, 0, 4, 7);
	quad(6, 5, 1, 2);
	quad(4, 5, 6, 7);
	quad(5, 4, 0, 1);
}
void generateGeometry( void )
{
	initCube();
	makeColorCube();
}


void initGPUBuffers( void )
{
	// Tạo một VAO - vertex array object
	GLuint vao;
    glGenVertexArrays( 1, &vao );     
    glBindVertexArray( vao );

    // Tạo và khởi tạo một buffer object
    GLuint buffer;
    glGenBuffers( 1, &buffer );
    glBindBuffer( GL_ARRAY_BUFFER, buffer );
    glBufferData( GL_ARRAY_BUFFER, sizeof(points)+sizeof(colors), NULL, GL_STATIC_DRAW );

	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(points), points);
	glBufferSubData(GL_ARRAY_BUFFER, sizeof(points), sizeof(colors), colors); 
	
}


void shaderSetup( void )
{
	// Nạp các shader và sử dụng chương trình shader
    program = InitShader( "vshader1.glsl", "fshader1.glsl" );   // hàm InitShader khai báo trong Angel.h
    glUseProgram( program );

    // Khởi tạo thuộc tính vị trí đỉnh từ vertex shader
    GLuint loc_vPosition = glGetAttribLocation( program, "vPosition" );
	glEnableVertexAttribArray( loc_vPosition );
    glVertexAttribPointer(loc_vPosition, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0) );

	GLuint loc_vColor = glGetAttribLocation(program, "vColor");
	glEnableVertexAttribArray(loc_vColor);
	glVertexAttribPointer(loc_vColor, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(sizeof(points)));

	model_loc = glGetUniformLocation(program, "model");
	view_loc = glGetUniformLocation(program, "view");
	projection_loc = glGetUniformLocation(program, "projection");
	glEnable(GL_DEPTH_TEST);

    glClearColor( 1.0, 1.0, 1.0, 1.0 );        /* Thiết lập màu trắng là màu xóa màn hình*/
}


GLfloat front_back_height = 0.2f, front_back_width = 0.8f, front_back_thick = 0.04f;
void front_back(GLfloat x, GLfloat y, GLfloat z)
{
	mat4 instance = Translate(x, y, z)
		* Scale(front_back_width, front_back_height, front_back_thick);
	glUniformMatrix4fv(model_loc, 1, GL_TRUE, model * instance);
	glDrawArrays(GL_TRIANGLES, 0, NumPoints);
}

GLfloat side_height = 0.2f, side_width = 0.8f, side_thick = 0.04f;
void side(GLfloat x, GLfloat y, GLfloat z)
{
	mat4 instance = Translate(x, y, z)
		* Scale(side_thick, side_height, side_width);
	glUniformMatrix4fv(model_loc, 1, GL_TRUE, model * instance);
	glDrawArrays(GL_TRIANGLES, 0, NumPoints);
}


GLfloat bottom_width = 0.8f, bottom_thick = 0.04f;
void bottom(GLfloat x, GLfloat y, GLfloat z)
{
	mat4 instance = Translate(x, y, z)
		* Scale(bottom_width, bottom_thick, bottom_width);
	glUniformMatrix4fv(model_loc, 1, GL_TRUE, model * instance);
	glDrawArrays(GL_TRIANGLES, 0, NumPoints);
}

GLfloat tayKeo_width = 0.05f, tayKeo_len = 0.2f;
void tayKeo(GLfloat x, GLfloat y, GLfloat z) {
	mat4 instance = Translate(x, y, z)
		* Scale(tayKeo_len, tayKeo_width, tayKeo_width);
	glUniformMatrix4fv(model_loc, 1, GL_TRUE, model * instance);
	glDrawArrays(GL_TRIANGLES, 0, NumPoints);
}

void tuKeo() {
	side(-0.5 * bottom_width , 0.5 * side_height - 0.5 * bottom_thick, 0);
	side(0.5 * bottom_width, 0.5 * side_height - 0.5 * bottom_thick, 0);
	front_back(0, 0.5 * front_back_height - 0.5 * bottom_thick, -0.5 * bottom_width);
	front_back(0, 0.5 * front_back_height - 0.5 * bottom_thick, 0.5 * bottom_width);
	bottom(0, 0, 0);
}

GLfloat theta[] = { 0, 0, 0 };
GLfloat move;
void nganKeo() {
	model = RotateX(theta[0]) * RotateY(theta[1]) * Translate(0, 0, move);
	tuKeo();
	model = model * Translate(0.0, 0.5 * front_back_height, 0.5 * bottom_width + 0.5 * front_back_thick + 0.5 * tayKeo_width) * RotateZ(theta[2])  
		*Translate(0.0, -0.5 * front_back_height, -(0.5 * bottom_width + 0.5 * front_back_thick + 0.5 * tayKeo_width));
	tayKeo(0.0,0.5 * front_back_height, 0.5 * bottom_width + 0.5 * front_back_thick + 0.5 * tayKeo_width);

}
void display(void)
{

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	vec4 eye = vec4(5, 3, 10, 0);
	vec4 at = vec4(0, 0, 0, 1);
	vec4 up = vec4(0, 1, 0, 1);

	mat4 v = LookAt(eye, at, up);
	glUniformMatrix4fv(view_loc, 1, GL_TRUE, v);

	mat4 p = Frustum(l, r, bot, top, zNear, zFar);
	glUniformMatrix4fv(projection_loc, 1, GL_TRUE, p);
	nganKeo();

	glutSwapBuffers();
}


void keyboard(unsigned char key, int x, int y)
{
	switch (key) {
	case 'b':
		theta[0] += 5;
		if (theta[0] > 360) theta[0] -= 360;
		glutPostRedisplay();
		break;
	case 'B':
		// một số lệnh 
		theta[0] -= 5;
		if (theta[0] > 360) theta[0] -= 360;
		glutPostRedisplay();
		break;

	case 'u':
		// một số lệnh 
		theta[1] += 5;
		if (theta[1] > 360) theta[1] -= 360;
		glutPostRedisplay();
		break;
	case 'U':
		// một số lệnh 
		theta[1] -= 5;
		if (theta[1] > 360) theta[1] -= 360;
		glutPostRedisplay();
		break;
	case 'q':
		// một số lệnh 
		theta[2] += 5;
		if (theta[2] > 360) theta[2] -= 360;
		glutPostRedisplay();
		break;
	case 'Q':
		// một số lệnh 
		theta[2] -= 5;
		if (theta[2] > 360) theta[2] -= 360;
		glutPostRedisplay();
		break;
	case 't':
		// một số lệnh 
		move += 0.1 * bottom_width;
		glutPostRedisplay();
		break;
	case 's':
		// một số lệnh 
		move -= 0.1 * bottom_width;
		glutPostRedisplay();
		break;
	default:
		break;
	}
}


int main( int argc, char **argv )
{
	// main function: program starts here

    glutInit( &argc, argv );                       
    glutInitDisplayMode( GLUT_DOUBLE|GLUT_RGBA);
    glutInitWindowSize( 640, 640 );                 
	glutInitWindowPosition(100,150);               
    glutCreateWindow( "Drawing a Robot Arm without stack" );            

   
	glewInit();										

    generateGeometry( );                          
    initGPUBuffers( );							   
    shaderSetup( );                               

    glutDisplayFunc( display );                   
    glutKeyboardFunc( keyboard );                  

	glutMainLoop();
    return 0;
}
