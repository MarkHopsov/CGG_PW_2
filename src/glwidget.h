#ifndef GLWIDGET_H
#define GLWIDGET_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions_3_3_Core>
#include <QKeyEvent>
#include <vector>

class GLWidget : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core
{
    Q_OBJECT
public:
    explicit GLWidget(QWidget *parent = nullptr);
    ~GLWidget() override;

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    // Объекты для заданий 1 и 2
    GLuint vao = 0;
    GLuint vbo = 0;
    GLuint program = 0;
    GLint projLoc = -1;

    // Объекты для задания 3
    GLuint vao_task3 = 0;
    GLuint vbo_task3 = 0;

    // Объекты для задания 4
    GLuint vao_task4 = 0;
    GLuint vbo_task4 = 0;

    // Объекты для задания 5
    GLuint vao_task5 = 0;
    GLuint vbo_task5 = 0;
    GLuint vao_task5_strip = 0;
    GLuint vbo_task5_strip = 0;
    GLuint vao_task5_fan = 0;
    GLuint vbo_task5_fan = 0;
    GLuint color_vbo_task5 = 0;
    GLuint color_vbo_task5_strip = 0;
    GLuint color_vbo_task5_fan = 0;

    // Объекты для задания 6
    GLuint vao_task6 = 0;
    GLuint vbo_task6 = 0;
    GLuint color_vbo_task6 = 0;

    // Объекты для задания 7
    GLuint vao_task7 = 0;
    GLuint vbo_task7 = 0;
    GLuint color_vbo_task7 = 0;
    bool useFlatShading = false;
    GLuint program_flat = 0;
    GLint projLoc_flat = -1;

    // Объекты для задания 8
    int faceDisplayMode = 0; // 0 = вершины, 1 = лицевые грани закрашены/обратные - линии, 2 = каркас
    GLuint program_wireframe = 0;  // Шейдер для каркасного режима
    GLint projLoc_wireframe = -1;
    GLuint vao_task8 = 0;
    GLuint vbo_task8 = 0;
    GLuint color_vbo_task8 = 0;

    // Переменные для управления
    int currentTask = 1;
    int n = 6;
    float lineWidth = 3.0f;
    int triangleMode = 0; // 0=GL_TRIANGLES, 1=GL_TRIANGLE_STRIP, 2=GL_TRIANGLE_FAN

    // Вспомогательные методы
    GLuint compileShader(GLenum type, const char* src);
    GLuint linkProgram(GLuint vs, GLuint fs);
    void checkShaderCompile(GLuint shader, const char* name);
    void checkProgramLink(GLuint prog, const char* name);
    void drawTask8_VerticesOnly();
    void drawTask8_FrontFilledBackLines();
    void drawTask8_Wireframe();
    void generateRegularPolygonVertices(std::vector<float>& vertices, float radius = 0.5f);

    // Методы для отрисовки заданий
    void drawTask1();
    void drawTask2();
    void drawTask3();
    void drawTask4();
    void drawTask5();
    void drawTask6();
    void drawTask7();
    void drawTask8();
};

#endif // GLWIDGET_H
