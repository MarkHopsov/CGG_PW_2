#include <ctime>
#include <cstdlib>
#include "glwidget.h"
#include <QDebug>
#include <vector>
#include <cmath>

GLWidget::GLWidget(QWidget *parent) : QOpenGLWidget(parent)
{
    srand(static_cast<unsigned int>(time(nullptr)));
}

GLWidget::~GLWidget()
{
    makeCurrent();
    // Задания 1 и 2
    if (vbo) glDeleteBuffers(1, &vbo);
    if (vao) glDeleteVertexArrays(1, &vao);

    // Задание 3
    if (vbo_task3) glDeleteBuffers(1, &vbo_task3);
    if (vao_task3) glDeleteVertexArrays(1, &vao_task3);

    // Задание 4
    if (vbo_task4) glDeleteBuffers(1, &vbo_task4);
    if (vao_task4) glDeleteVertexArrays(1, &vao_task4);

    // Задание 5
    if (vbo_task5) glDeleteBuffers(1, &vbo_task5);
    if (vao_task5) glDeleteVertexArrays(1, &vao_task5);
    if (color_vbo_task5) glDeleteBuffers(1, &color_vbo_task5);
    if (vbo_task5_strip) glDeleteBuffers(1, &vbo_task5_strip);
    if (vao_task5_strip) glDeleteVertexArrays(1, &vao_task5_strip);
    if (color_vbo_task5_strip) glDeleteBuffers(1, &color_vbo_task5_strip);
    if (vbo_task5_fan) glDeleteBuffers(1, &vbo_task5_fan);
    if (vao_task5_fan) glDeleteVertexArrays(1, &vao_task5_fan);
    if (color_vbo_task5_fan) glDeleteBuffers(1, &color_vbo_task5_fan);

    // Задание 6
    if (vbo_task6) glDeleteBuffers(1, &vbo_task6);
    if (vao_task6) glDeleteVertexArrays(1, &vao_task6);
    if (color_vbo_task6) glDeleteBuffers(1, &color_vbo_task6);

    // Задание 7
    if (vbo_task7) glDeleteBuffers(1, &vbo_task7);
    if (vao_task7) glDeleteVertexArrays(1, &vao_task7);
    if (color_vbo_task7) glDeleteBuffers(1, &color_vbo_task7);
    if (program) glDeleteProgram(program);
    if (program_flat) glDeleteProgram(program_flat);

    // Задание 8
    if (program_flat) glDeleteProgram(program_flat);
    if (program_wireframe) glDeleteProgram(program_wireframe);
    if (vbo_task8) glDeleteBuffers(1, &vbo_task8);
    if (vao_task8) glDeleteVertexArrays(1, &vao_task8);
    if (color_vbo_task8) glDeleteBuffers(1, &color_vbo_task8);

    if (program) glDeleteProgram(program);
    doneCurrent();
}

// Генерация вершин правильного n-угольника
void GLWidget::generateRegularPolygonVertices(std::vector<float>& vertices, float radius)
{
    vertices.clear();
    for (int i = 0; i < n; ++i) {
        float angle = 2.0f * M_PI * i / n;
        float x = radius * cos(angle);
        float y = radius * sin(angle);
        vertices.push_back(x);
        vertices.push_back(y);
        vertices.push_back(0.0f);
    }
}

void GLWidget::initializeGL()
{
    initializeOpenGLFunctions();

    // ==================== ПРОВЕРКА АППАРАТНЫХ ОГРАНИЧЕНИЙ ====================
    GLfloat lineWidthRange[2];
    glGetFloatv(GL_LINE_WIDTH_RANGE, lineWidthRange);
    GLfloat lineWidthGranularity;
    glGetFloatv(GL_LINE_WIDTH_GRANULARITY, &lineWidthGranularity);

    qDebug() << "=== ОГРАНИЧЕНИЯ ЛИНИЙ ===";
    qDebug() << "Диапазон толщины линий:" << lineWidthRange[0] << "-" << lineWidthRange[1];
    qDebug() << "Гранулярность:" << lineWidthGranularity;

    lineWidth = (lineWidthRange[0] + lineWidthRange[1]) / 2.0f;

    GLfloat pointSizeRange[2];
    glGetFloatv(GL_POINT_SIZE_RANGE, pointSizeRange);
    GLfloat pointSizeGranularity;
    glGetFloatv(GL_POINT_SIZE_GRANULARITY, &pointSizeGranularity);
    GLint maxSmoothSize;
    glGetIntegerv(GL_POINT_SIZE_MAX, &maxSmoothSize);

    qDebug() << "=== АППАРАТНЫЕ ОГРАНИЧЕНИЯ ТОЧЕК ===";
    qDebug() << "Диапазон размеров точек:" << pointSizeRange[0] << "-" << pointSizeRange[1];
    qDebug() << "Гранулярность изменения размера:" << pointSizeGranularity;
    qDebug() << "Максимальный размер для сглаживания:" << maxSmoothSize;

    // ==================== КОМПИЛЯЦИЯ ШЕЙДЕРОВ ====================
    const char* vertex_src =
        "#version 330 core\n"
        "layout(location = 0) in vec3 inPos;\n"
        "layout(location = 1) in vec3 inColor;\n"
        "uniform mat4 uProj;\n"
        "out vec3 fragColor;\n"
        "void main() {\n"
        "  gl_Position = uProj * vec4(inPos, 1.0);\n"
        "  fragColor = inColor;\n"
        "}\n";

    const char* frag_src =
        "#version 330 core\n"
        "in vec3 fragColor;\n"
        "out vec4 outColor;\n"
        "void main() { outColor = vec4(fragColor, 1.0); }\n";

    GLuint vs = compileShader(GL_VERTEX_SHADER, vertex_src);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, frag_src);
    program = linkProgram(vs, fs);
    projLoc = glGetUniformLocation(program, "uProj");

    glDeleteShader(vs);
    glDeleteShader(fs);

    // ==================== ШЕЙДЕРЫ ДЛЯ ПЛОСКОГО ТОНИРОВАНИЯ ====================
    const char* vertex_src_flat =
        "#version 330 core\n"
        "layout(location = 0) in vec3 inPos;\n"
        "layout(location = 1) in vec3 inColor;\n"
        "uniform mat4 uProj;\n"
        "flat out vec3 fragColor;\n"  // Ключевое отличие - наличие flat
        "void main() {\n"
        "  gl_Position = uProj * vec4(inPos, 1.0);\n"
        "  fragColor = inColor;\n"
        "}\n";

    const char* frag_src_flat =
        "#version 330 core\n"
        "flat in vec3 fragColor;\n"  // Ключевое отличие - наличие flat
        "out vec4 outColor;\n"
        "void main() { outColor = vec4(fragColor, 1.0); }\n";

    GLuint vs_flat = compileShader(GL_VERTEX_SHADER, vertex_src_flat);
    GLuint fs_flat = compileShader(GL_FRAGMENT_SHADER, frag_src_flat);
    program_flat = linkProgram(vs_flat, fs_flat);
    projLoc_flat = glGetUniformLocation(program_flat, "uProj");

    glDeleteShader(vs_flat);
    glDeleteShader(fs_flat);

    // ==================== ШЕЙДЕР ДЛЯ КАРКАСНОГО РЕЖИМА ====================
    const char* vertex_src_wireframe =
        "#version 330 core\n"
        "layout(location = 0) in vec3 inPos;\n"
        "uniform mat4 uProj;\n"
        "void main() {\n"
        "  gl_Position = uProj * vec4(inPos, 1.0);\n"
        "}\n";

    const char* frag_src_wireframe =
        "#version 330 core\n"
        "out vec4 outColor;\n"
        "void main() { outColor = vec4(1.0, 1.0, 1.0, 1.0); }\n"; // Белый цвет для линий

    GLuint vs_wireframe = compileShader(GL_VERTEX_SHADER, vertex_src_wireframe);
    GLuint fs_wireframe = compileShader(GL_FRAGMENT_SHADER, frag_src_wireframe);
    program_wireframe = linkProgram(vs_wireframe, fs_wireframe);
    projLoc_wireframe = glGetUniformLocation(program_wireframe, "uProj");

    glDeleteShader(vs_wireframe);
    glDeleteShader(fs_wireframe);

    // ==================== ЗАДАНИЯ 1 и 2: ВЕРШИНЫ ШЕСТИУГОЛЬНИКА И ШЕСТИУГОЛЬНИК ====================
    std::vector<float> vertices;
    generateRegularPolygonVertices(vertices);

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glBindVertexArray(0);

    // ==================== ЗАДАНИЕ 3: ПЕРВАЯ ФИГУРА (ЛОМАНАЯ) ====================
    std::vector<float> task3_vertices = {
        -0.8f, 0.6f, 0.0f,
        -0.8f, -0.3f, 0.0f,
        -0.3f, -0.3f, 0.0f,
        -0.5f, 0.0f, 0.0f,
        -0.1f, 0.4f, 0.0f,
        0.3f, 0.0f, 0.0f,
        0.1f, -0.3f, 0.0f,
        0.8f, -0.3f, 0.0f
    };

    glGenVertexArrays(1, &vao_task3);
    glGenBuffers(1, &vbo_task3);
    glBindVertexArray(vao_task3);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_task3);
    glBufferData(GL_ARRAY_BUFFER, task3_vertices.size() * sizeof(float), task3_vertices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glBindVertexArray(0);

    // ==================== ЗАДАНИЕ 4: ВТОРАЯ ФИГУРА (ЗАМКНУТАЯ) ====================
    std::vector<float> task4_vertices = {
        -0.2f, 0.2f, 0.0f,
        0.8f, 0.2f, 0.0f,
        0.8f, 0.8f, 0.0f,
        0.1f, 0.5f, 0.0f,
        -0.3f, 0.8f, 0.0f,
        -0.8f, 0.4f, 0.0f,
        -0.6f, -0.4f, 0.0f,
        0.2f, -0.8f, 0.0f
    };

    glGenVertexArrays(1, &vao_task4);
    glGenBuffers(1, &vbo_task4);
    glBindVertexArray(vao_task4);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_task4);
    glBufferData(GL_ARRAY_BUFFER, task4_vertices.size() * sizeof(float), task4_vertices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glBindVertexArray(0);

    // ==================== ЗАДАНИЕ 5: РАЗБИТИЕ НА ТРЕУГОЛЬНИКИ ====================
    // Используем вершины из задания 4 и создаем разные варианты разбиения

    // Определяем вершины для удобства
    struct Vertex { float x, y, z; };
    Vertex a1 = {-0.2f, 0.2f, 0.0f};
    Vertex a2 = {0.8f, 0.2f, 0.0f};
    Vertex a3 = {0.8f, 0.8f, 0.0f};
    Vertex a4 = {0.1f, 0.5f, 0.0f};
    Vertex a5 = {-0.3f, 0.8f, 0.0f};
    Vertex a6 = {-0.8f, 0.4f, 0.0f};
    Vertex a7 = {-0.6f, -0.4f, 0.0f};
    Vertex a8 = {0.2f, -0.8f, 0.0f};

    // 1. GL_TRIANGLES - отдельные треугольники (6 треугольников, 18 вершин)
    std::vector<float> task5_vertices;
    std::vector<float> task5_colors;

    // Треугольники согласно новой триангуляции
    std::vector<std::vector<Vertex>> triangles = {
        {a1, a2, a3},  // Треугольник 1
        {a1, a3, a4},  // Треугольник 2
        {a1, a4, a5},  // Треугольник 3
        {a1, a5, a6},  // Треугольник 4
        {a1, a6, a7},  // Треугольник 5
        {a1, a7, a8}   // Треугольник 6
    };

    // Создаем вершины и цвета для GL_TRIANGLES
    for (const auto& triangle : triangles) {
        // Случайный цвет для каждого треугольника
        float r = static_cast<float>(rand()) / RAND_MAX;
        float g = static_cast<float>(rand()) / RAND_MAX;
        float b = static_cast<float>(rand()) / RAND_MAX;

        // Добавляем все 3 вершины треугольника
        for (const auto& vertex : triangle) {
            task5_vertices.push_back(vertex.x);
            task5_vertices.push_back(vertex.y);
            task5_vertices.push_back(vertex.z);

            // Один цвет для всего треугольника
            task5_colors.push_back(r);
            task5_colors.push_back(g);
            task5_colors.push_back(b);
        }
    }

    // VAO для GL_TRIANGLES
    glGenVertexArrays(1, &vao_task5);
    glGenBuffers(1, &vbo_task5);
    glGenBuffers(1, &color_vbo_task5);

    glBindVertexArray(vao_task5);

    // Вершины
    glBindBuffer(GL_ARRAY_BUFFER, vbo_task5);
    glBufferData(GL_ARRAY_BUFFER, task5_vertices.size() * sizeof(float), task5_vertices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    // Цвета
    glBindBuffer(GL_ARRAY_BUFFER, color_vbo_task5);
    glBufferData(GL_ARRAY_BUFFER, task5_colors.size() * sizeof(float), task5_colors.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glBindVertexArray(0);

    // 2. GL_TRIANGLE_STRIP - лента треугольников
    std::vector<float> task5_strip_vertices;
    std::vector<float> task5_strip_colors;

    // Для ленты используем последовательность, в которой каждый последущий треугольник содержит одну грань предыдущего. Т.е. (a1, a2, a3), (a1, a3, a4), (a1, a4, a5) и т.д.
    std::vector<Vertex> strip_sequence = {a1, a2, a3, a1, a3, a4, a1, a4, a5, a1, a5, a6, a1, a6, a7, a1, a7, a8};

    for (const auto& vertex : strip_sequence) {
        task5_strip_vertices.push_back(vertex.x);
        task5_strip_vertices.push_back(vertex.y);
        task5_strip_vertices.push_back(vertex.z);

        // Случайный цвет для каждой вершины
        float r = static_cast<float>(rand()) / RAND_MAX;
        float g = static_cast<float>(rand()) / RAND_MAX;
        float b = static_cast<float>(rand()) / RAND_MAX;
        task5_strip_colors.push_back(r);
        task5_strip_colors.push_back(g);
        task5_strip_colors.push_back(b);
    }

    glGenVertexArrays(1, &vao_task5_strip);
    glGenBuffers(1, &vbo_task5_strip);
    glGenBuffers(1, &color_vbo_task5_strip);

    glBindVertexArray(vao_task5_strip);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_task5_strip);
    glBufferData(GL_ARRAY_BUFFER, task5_strip_vertices.size() * sizeof(float), task5_strip_vertices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glBindBuffer(GL_ARRAY_BUFFER, color_vbo_task5_strip);
    glBufferData(GL_ARRAY_BUFFER, task5_strip_colors.size() * sizeof(float), task5_strip_colors.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glBindVertexArray(0);

    // 3. GL_TRIANGLE_FAN - веер треугольников
    std::vector<float> task5_fan_vertices;
    std::vector<float> task5_fan_colors;

    // Добавляем вершины, начиная с центральной
    std::vector<Vertex> fan_sequence = {a1, a2, a3, a4, a5, a6, a7, a8};

    for (const auto& vertex : fan_sequence) {
        task5_fan_vertices.push_back(vertex.x);
        task5_fan_vertices.push_back(vertex.y);
        task5_fan_vertices.push_back(vertex.z);
    }

    // Разные цвета для каждой вершины
    for (size_t i = 0; i < fan_sequence.size(); ++i) {
        float r = static_cast<float>(rand()) / RAND_MAX;
        float g = static_cast<float>(rand()) / RAND_MAX;
        float b = static_cast<float>(rand()) / RAND_MAX;
        task5_fan_colors.push_back(r);
        task5_fan_colors.push_back(g);
        task5_fan_colors.push_back(b);
    }

    glGenVertexArrays(1, &vao_task5_fan);
    glGenBuffers(1, &vbo_task5_fan);
    glGenBuffers(1, &color_vbo_task5_fan);

    glBindVertexArray(vao_task5_fan);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_task5_fan);
    glBufferData(GL_ARRAY_BUFFER, task5_fan_vertices.size() * sizeof(float), task5_fan_vertices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glBindBuffer(GL_ARRAY_BUFFER, color_vbo_task5_fan);
    glBufferData(GL_ARRAY_BUFFER, task5_fan_colors.size() * sizeof(float), task5_fan_colors.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glBindVertexArray(0);

    // ==================== ЗАДАНИЕ 6: ПРАВИЛЬНЫЙ ШЕСТИУГОЛЬНИК ВЕЕРОМ ТРЕУГОЛЬНИКОВ ====================
    std::vector<float> task6_vertices;
    std::vector<float> task6_colors;

    // Генерируем вершины правильного шестиугольника
    std::vector<float> hexagon_vertices;
    generateRegularPolygonVertices(hexagon_vertices, 0.6f); // Радиус 0.6

    // Для веера: центральная вершина + вершины шестиугольника
    Vertex center = {0.0f, 0.0f, 0.0f};

    // Центральная вершина
    task6_vertices.push_back(center.x);
    task6_vertices.push_back(center.y);
    task6_vertices.push_back(center.z);

    // Вершины шестиугольника
    for (int i = 0; i < n; ++i) {
        task6_vertices.push_back(hexagon_vertices[i * 3]);
        task6_vertices.push_back(hexagon_vertices[i * 3 + 1]);
        task6_vertices.push_back(hexagon_vertices[i * 3 + 2]);
    }

    // Замыкаем веер первой вершиной
    task6_vertices.push_back(hexagon_vertices[0]);
    task6_vertices.push_back(hexagon_vertices[1]);
    task6_vertices.push_back(hexagon_vertices[2]);

    // Цвета для веера - каждый треугольник своего цвета
    float center_r6 = static_cast<float>(rand()) / RAND_MAX;
    float center_g6 = static_cast<float>(rand()) / RAND_MAX;
    float center_b6 = static_cast<float>(rand()) / RAND_MAX;

    // Центральная вершина
    task6_colors.push_back(center_r6);
    task6_colors.push_back(center_g6);
    task6_colors.push_back(center_b6);

    // Вершины шестиугольника - разные цвета для каждого треугольника
    for (int i = 0; i <= n; ++i) { // n+1 вершин для замыкания
        float r = static_cast<float>(rand()) / RAND_MAX;
        float g = static_cast<float>(rand()) / RAND_MAX;
        float b = static_cast<float>(rand()) / RAND_MAX;
        task6_colors.push_back(r);
        task6_colors.push_back(g);
        task6_colors.push_back(b);
    }

    // Создаем VAO и VBO для задания 6
    glGenVertexArrays(1, &vao_task6);
    glGenBuffers(1, &vbo_task6);
    glGenBuffers(1, &color_vbo_task6);

    glBindVertexArray(vao_task6);

    // Вершины
    glBindBuffer(GL_ARRAY_BUFFER, vbo_task6);
    glBufferData(GL_ARRAY_BUFFER, task6_vertices.size() * sizeof(float), task6_vertices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    // Цвета
    glBindBuffer(GL_ARRAY_BUFFER, color_vbo_task6);
    glBufferData(GL_ARRAY_BUFFER, task6_colors.size() * sizeof(float), task6_colors.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glBindVertexArray(0);

    // ==================== ЗАДАНИЕ 7: ТРЕТЬЯ ФИГУРА ====================
    std::vector<float> task7_vertices = {
        -0.2f, 0.2f, 0.0f,   // v0
        0.1f, 0.2f, 0.0f,    // v1
        0.1f, -0.8f, 0.0f,   // v2
        0.8f, -0.8f, 0.0f,   // v3
        0.6f, 0.8f, 0.0f,    // v4
        -0.3f, 0.5f, 0.0f,   // v5
        -0.8f, 0.7f, 0.0f,   // v6
        -0.8f, -0.8f, 0.0f,  // v7
        -0.2f, -0.8f, 0.0f,  // v8
        -0.6f, -0.4f, 0.0f   // v9
    };

    // Разбиваем фигуру на треугольники
    std::vector<float> task7_triangles_vertices;
    std::vector<float> task7_triangles_colors;

    // Определяем треугольники
    std::vector<std::vector<int>> task7_triangulation = {
        {0, 1, 5},  // Треугольник 1
        {1, 2, 3},  // Треугольник 2
        {1, 3, 4},  // Треугольник 3
        {1, 4, 5},  // Треугольник 4
        {0, 5, 6},  // Треугольник 5
        {0, 6, 9},  // Треугольник 6
        {6, 7, 9},  // Треугольник 7
        {7, 8, 9},  // Треугольник 8
    };

    // Создаем вершины и цвета для треугольников
    for (const auto& triangle : task7_triangulation) {
        // Базовый цвет для треугольника
        float base_r = static_cast<float>(rand()) / RAND_MAX;
        float base_g = static_cast<float>(rand()) / RAND_MAX;
        float base_b = static_cast<float>(rand()) / RAND_MAX;

        // Добавляем все 3 вершины треугольника с РАЗНЫМИ цветами
        for (int i = 0; i < 3; i++) {
            int vertex_index = triangle[i];
            task7_triangles_vertices.push_back(task7_vertices[vertex_index * 3]);
            task7_triangles_vertices.push_back(task7_vertices[vertex_index * 3 + 1]);
            task7_triangles_vertices.push_back(task7_vertices[vertex_index * 3 + 2]);

            // РАЗНЫЕ цвета для каждой вершины треугольника
            // Это создаст градиент при плавном тонировании
            float r = base_r * (0.7f + 0.9f * i);
            float g = base_g * (0.7f + 0.9f * i);
            float b = base_b * (0.7f + 0.9f * i);

            task7_triangles_colors.push_back(r);
            task7_triangles_colors.push_back(g);
            task7_triangles_colors.push_back(b);
        }
    }

    // Создаем VAO и VBO для задания 7
    glGenVertexArrays(1, &vao_task7);
    glGenBuffers(1, &vbo_task7);
    glGenBuffers(1, &color_vbo_task7);

    glBindVertexArray(vao_task7);

    // Вершины
    glBindBuffer(GL_ARRAY_BUFFER, vbo_task7);
    glBufferData(GL_ARRAY_BUFFER, task7_triangles_vertices.size() * sizeof(float), task7_triangles_vertices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    // Цвета
    glBindBuffer(GL_ARRAY_BUFFER, color_vbo_task7);
    glBufferData(GL_ARRAY_BUFFER, task7_triangles_colors.size() * sizeof(float), task7_triangles_colors.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glBindVertexArray(0);

    // В GLWidget::initializeGL() после создания данных для задания 7 добавьте:

    // ==================== ЗАДАНИЕ 8: ПЕРЕДНИЕ И ЗАДНИЕ ГРАНИ ====================
    // Берем фигуру из задания 7 и делаем некоторые грани задними
    std::vector<float> task8_vertices = task7_triangles_vertices;
    std::vector<float> task8_colors = task7_triangles_colors;

    // Делаем некоторые треугольники задними (меняем порядок вершин на противоположный)
    // Например, делаем каждый второй треугольник задним
    for (size_t i = 0; i < task8_vertices.size(); i += 9) {
        if (i % 18 == 0) { // Каждый второй треугольник (0, 2, 4, 6)
            // Меняем порядок вершин: 0-1-2 становится 0-2-1
            std::swap(task8_vertices[i + 3], task8_vertices[i + 6]);
            std::swap(task8_vertices[i + 4], task8_vertices[i + 7]);
            std::swap(task8_vertices[i + 5], task8_vertices[i + 8]);

            // Также меняем цвета соответствующих вершин
            std::swap(task8_colors[i + 3], task8_colors[i + 6]);
            std::swap(task8_colors[i + 4], task8_colors[i + 7]);
            std::swap(task8_colors[i + 5], task8_colors[i + 8]);
        }
    }

    // Создаем VAO и VBO для задания 8
    glGenVertexArrays(1, &vao_task8);
    glGenBuffers(1, &vbo_task8);
    glGenBuffers(1, &color_vbo_task8);

    glBindVertexArray(vao_task8);

    // Вершины
    glBindBuffer(GL_ARRAY_BUFFER, vbo_task8);
    glBufferData(GL_ARRAY_BUFFER, task8_vertices.size() * sizeof(float), task8_vertices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    // Цвета
    glBindBuffer(GL_ARRAY_BUFFER, color_vbo_task8);
    glBufferData(GL_ARRAY_BUFFER, task8_colors.size() * sizeof(float), task8_colors.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glBindVertexArray(0);

    // Черный фон
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
}

void GLWidget::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);

    // Ортографическая проекция с учетом aspect ratio
    float aspect = (h == 0) ? 1.0f : (float)w / (float)h;
    float l = -aspect, r = aspect, b = -1.0f, t = 1.0f;
    float n = -1.0f, f = 1.0f;

    float rl = r - l;
    float tb = t - b;
    float fn = f - n;

    float proj[16];
    proj[0]  = 2.0f / rl; proj[1]  = 0.0f;       proj[2]  = 0.0f;        proj[3]  = 0.0f;
    proj[4]  = 0.0f;       proj[5]  = 2.0f / tb; proj[6]  = 0.0f;        proj[7]  = 0.0f;
    proj[8]  = 0.0f;       proj[9]  = 0.0f;       proj[10] = -2.0f / fn;  proj[11] = 0.0f;
    proj[12] = -(r + l) / rl; proj[13] = -(t + b) / tb; proj[14] = -(f + n) / fn; proj[15] = 1.0f;

    glUseProgram(program);
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, proj);
    glUseProgram(0);

    // Обновляем матрицу проекции для программы плоского тонирования
    glUseProgram(program_flat);
    glUniformMatrix4fv(projLoc_flat, 1, GL_FALSE, proj);
    glUseProgram(0);

    // Обновляем матрицу проекции для программы каркасного режима
    glUseProgram(program_wireframe);
    glUniformMatrix4fv(projLoc_wireframe, 1, GL_FALSE, proj);
    glUseProgram(0);
}

void GLWidget::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Переключение между заданиями
    switch (currentTask) {
    case 1:
        drawTask1();
        break;
    case 2:
        drawTask2();
        break;
    case 3:
        drawTask3();
        break;
    case 4:
        drawTask4();
        break;
    case 5:
        drawTask5();
        break;
    case 6:
        drawTask6();
        break;
    case 7:
        drawTask7();
        break;
    case 8:
        drawTask8();
        break;
    default:
        drawTask1();
        break;
    }
}

void GLWidget::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_1: currentTask = 1; setWindowTitle("Задание 1. Точки правильного шестиугольника"); break;
    case Qt::Key_2: currentTask = 2; setWindowTitle("Задание 2. Правильный шестиугольник"); break;
    case Qt::Key_3: currentTask = 3; setWindowTitle("Задание 3. Первая фигура (ломаная линия)"); break;
    case Qt::Key_4: currentTask = 4; setWindowTitle("Задание 4. Вторая фигура (замкнутая ломаная)"); break;
    case Qt::Key_5: currentTask = 5; setWindowTitle("Задание 5. Разбиение на треугольники"); break;
    case Qt::Key_6: currentTask = 6; setWindowTitle("Задание 6. Правильный шестиугольник веером треугольников"); break;
    case Qt::Key_7: currentTask = 7; setWindowTitle("Задание 7. Третья фигура (разбитая на треугольники)"); break;
    case Qt::Key_8:
        currentTask = 8;
        faceDisplayMode = 0;
        setWindowTitle("Задание 8. Режим: только вершины");
        break;
    case Qt::Key_Up:
        if (currentTask == 2 && lineWidth < 10.0f) {
            lineWidth += 1.0f;
            update();
        }
        break;
    case Qt::Key_Down:
        if (currentTask == 2 && lineWidth > 1.0f) {
            lineWidth -= 1.0f;
            update();
        }
        break;
    case Qt::Key_A: // Переключение режимов треугольников в задании 5
        if (currentTask == 5) {
            triangleMode = (triangleMode + 1) % 3;
            QString modeName;
            switch (triangleMode) {
            case 0: modeName = "GL_TRIANGLES"; break;
            case 1: modeName = "GL_TRIANGLE_STRIP"; break;
            case 2: modeName = "GL_TRIANGLE_FAN"; break;
            }
            setWindowTitle("Задание 5. Разбиение на треугольники - " + modeName);
        }
        break;
    case Qt::Key_S: // Переключение раежима тонирования в задании 7
        if (currentTask == 7) {
            useFlatShading = !useFlatShading;
            QString mode = useFlatShading ? "Плоское тонирование" : "Плавное тонирование";
            setWindowTitle("Задание 7. " + mode);
            update();
        }
        break;
    case Qt::Key_D: // Переключение режимов отображения в задании 8
        if (currentTask == 8) {
            faceDisplayMode = (faceDisplayMode + 1) % 3;
            QString modeName;
            switch (faceDisplayMode) {
            case 0: modeName = "Только вершины"; break;
            case 1: modeName = "Лицевые закрашены, обратные - линии"; break;
            case 2: modeName = "Каркасное изображение"; break;
            }
            setWindowTitle("Задание 8. Режим: " + modeName);
            update();
        }
        break;
    }

    QOpenGLWidget::keyPressEvent(event);
    update();
}

// ЗАДАНИЕ 1. Точки правильного шестиугольника
void GLWidget::drawTask1()
{
    glBindVertexArray(vao);
    glUseProgram(program);

    glPointSize(25);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDrawArrays(GL_POINTS, 0, n);

    glDisable(GL_POINT_SMOOTH);
    glDisable(GL_BLEND);

    glBindVertexArray(0);
    glUseProgram(0);
}

// ЗАДАНИЕ 2. Правильный шестиугольник
void GLWidget::drawTask2()
{
    glBindVertexArray(vao);
    glUseProgram(program);

    // ВКЛЮЧАЕМ СГЛАЖИВАНИЕ ЛИНИЙ
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // УСТАНАВЛИВАЕМ ТОЛЩИНУ ЛИНИИ
    glLineWidth(lineWidth);

    // РИСУЕМ ШЕСТИУГОЛЬНИК КАК ЗАМКНУТУЮ ЛИНИЮ
    glDrawArrays(GL_LINE_LOOP, 0, n);

    glDisable(GL_LINE_SMOOTH);
    glDisable(GL_BLEND);

    glBindVertexArray(0);
    glUseProgram(0);
}

// ЗАДАНИЕ 3. Первая фигура (ломаная линия)
void GLWidget::drawTask3()
{
    glBindVertexArray(vao_task3);
    glUseProgram(program);

    // ВКЛЮЧАЕМ СГЛАЖИВАНИЕ ЛИНИЙ
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // УСТАНАВЛИВАЕМ ТОЛЩИНУ ЛИНИИ
    glLineWidth(2.0f);

    // РИСУЕМ ЛОМАНУЮ ЛИНИЮ (8 точек)
    glDrawArrays(GL_LINE_STRIP, 0, 8);

    glDisable(GL_LINE_SMOOTH);
    glDisable(GL_BLEND);

    glBindVertexArray(0);
    glUseProgram(0);
}

// ЗАДАНИЕ 4. Вторая фигура (замкнутая ломаная)
void GLWidget::drawTask4()
{
    glBindVertexArray(vao_task4);
    glUseProgram(program);

    // ВКЛЮЧАЕМ СГЛАЖИВАНИЕ ЛИНИЙ
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // УСТАНАВЛИВАЕМ ТОЛЩИНУ ЛИНИИ
    glLineWidth(2.0f);

    // РИСУЕМ ЗАМКНУТУЮ ЛОМАНУЮ ЛИНИЮ (8 точек)
    // GL_LINE_LOOP автоматически соединяет последнюю точку с первой
    glDrawArrays(GL_LINE_LOOP, 0, 8);

    glDisable(GL_LINE_SMOOTH);
    glDisable(GL_BLEND);

    glBindVertexArray(0);
    glUseProgram(0);
}

// ЗАДАНИЕ 5. Разбиение второй фигуры на треугольники
void GLWidget::drawTask5()
{
    glUseProgram(program);

    // В зависимости от выбранного режима рисуем разными примитивами
    switch (triangleMode) {
    case 0: // GL_TRIANGLES - отдельные треугольники
        glBindVertexArray(vao_task5);
        glDrawArrays(GL_TRIANGLES, 0, 18); // 6 треугольников × 3 вершины = 18
        break;
    case 1: // GL_TRIANGLE_STRIP - лента треугольников
        glBindVertexArray(vao_task5_strip);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 18); // 6 треугольников × 3 вершины = 18
        break;
    case 2: // GL_TRIANGLE_FAN - веер треугольников
        glBindVertexArray(vao_task5_fan);
        glDrawArrays(GL_TRIANGLE_FAN, 0, 8); // всего 8 вершин
        break;
    }

    glBindVertexArray(0);
    glUseProgram(0);
}

// ЗАДАНИЕ 6. Правильный шестиугольник веером треугольников
void GLWidget::drawTask6()
{
    glBindVertexArray(vao_task6);
    glUseProgram(program);

    // Рисуем веером треугольников
    // 1 центр + 6 вершин + 1 замыкающая = 8 вершин
    glDrawArrays(GL_TRIANGLE_FAN, 0, 8);

    glBindVertexArray(0);
    glUseProgram(0);
}

// ЗАДАНИЕ 7. Третья фигура из треугольников
void GLWidget::drawTask7()
{
    if (useFlatShading) {
        // Плоское тонирование
        glUseProgram(program_flat);
        glBindVertexArray(vao_task7);
        glDrawArrays(GL_TRIANGLES, 0, 24);
        glBindVertexArray(0);
        glUseProgram(0);
    }
    else {
        // Плавное тонирование
        glUseProgram(program);
        glBindVertexArray(vao_task7);
        glDrawArrays(GL_TRIANGLES, 0, 24);
        glBindVertexArray(0);
        glUseProgram(0);
    }
}

// ЗАДАНИЕ 8: Различные режимы отображения граней
void GLWidget::drawTask8()
{
    switch (faceDisplayMode) {
    case 0: // a) Лицевые и обратные грани изображались только вершинами
        drawTask8_VerticesOnly();
        break;
    case 1: // б) Лицевые грани закрашены, обратные - линии
        drawTask8_FrontFilledBackLines();
        break;
    case 2: // в) Лицевые и обратные грани линиями (каркас)
        drawTask8_Wireframe();
        break;
    }
}

// Методы для задания 8
// Режим 8a: Только вершины
void GLWidget::drawTask8_VerticesOnly()
{
    glBindVertexArray(vao_task8);
    glUseProgram(program);

    // Рисуем только вершины
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glPointSize(8.0f);
    glDrawArrays(GL_POINTS, 0, 24);

    glDisable(GL_POINT_SMOOTH);
    glDisable(GL_BLEND);

    glBindVertexArray(0);
    glUseProgram(0);
}

// Режим 8b: Лицевые грани закрашены, обратные - линии
void GLWidget::drawTask8_FrontFilledBackLines()
{
    // Включаем отсечение обратных граней
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK); // Отсекаем обратные грани

    // 1. Рисуем лицевые грани (закрашенные)
    glBindVertexArray(vao_task8);
    glUseProgram(program);
    glPolygonMode(GL_FRONT, GL_FILL);
    glDrawArrays(GL_TRIANGLES, 0, 24);

    // 2. Рисуем обратные грани (линии)
    glCullFace(GL_FRONT); // Теперь отсекаем лицевые грани
    glPolygonMode(GL_BACK, GL_LINE);
    glLineWidth(2.0f);

    // Используем простой шейдер для линий (белый цвет)
    glUseProgram(program_wireframe);
    glDrawArrays(GL_TRIANGLES, 0, 24);

    // Восстанавливаем настройки
    glDisable(GL_CULL_FACE);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glBindVertexArray(0);
    glUseProgram(0);
}

// Режим 8c: Каркасное изображение
void GLWidget::drawTask8_Wireframe()
{
    glBindVertexArray(vao_task8);
    glUseProgram(program_wireframe);

    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glLineWidth(2.0f);
    glDrawArrays(GL_TRIANGLES, 0, 24);

    // Восстанавливаем режим заливки
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glBindVertexArray(0);
    glUseProgram(0);
}

// Вспомогательные методы
GLuint GLWidget::compileShader(GLenum type, const char* src)
{
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    checkShaderCompile(s, (type==GL_VERTEX_SHADER) ? "vertex" : "fragment");
    return s;
}

GLuint GLWidget::linkProgram(GLuint vs, GLuint fs)
{
    GLuint p = glCreateProgram();
    glAttachShader(p, vs);
    glAttachShader(p, fs);
    glBindAttribLocation(p, 0, "inPos");
    glLinkProgram(p);
    checkProgramLink(p, "program");
    return p;
}

void GLWidget::checkShaderCompile(GLuint shader, const char* name)
{
    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        GLint len = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(len + 1);
        glGetShaderInfoLog(shader, len, nullptr, log.data());
        qDebug() << "Shader compile error (" << name << "):\n" << log.data();
    }
}

void GLWidget::checkProgramLink(GLuint prog, const char* name)
{
    GLint ok = 0;
    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok) {
        GLint len = 0;
        glGetProgramiv(prog, GL_INFO_LOG_LENGTH, &len);
        std::vector<char> log(len + 1);
        glGetProgramInfoLog(prog, len, nullptr, log.data());
        qDebug() << "Program link error (" << name << "):\n" << log.data();
    }
}
