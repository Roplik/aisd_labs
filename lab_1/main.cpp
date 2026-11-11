#include <cmath>
#include <complex>
#include <iostream>
#include <random>
#include <vector>

#include "point.hpp"
#include "polyline.hpp"

using namespace std;

template <typename T>
Polyline<T> createTrapezoidPolyline(T a, T b, T h, const Point<T>& startPoint) {
    Polyline<T> trapezoid(startPoint);

    Point<T> p2(startPoint.x, startPoint.y + h);
    Point<T> p3(startPoint.x + a, startPoint.y + h);
    Point<T> p4(startPoint.x + b, startPoint.y);

    trapezoid = trapezoid + p2;
    trapezoid = trapezoid + p3;
    trapezoid = trapezoid + p4;
    trapezoid = trapezoid + startPoint;

    return trapezoid;
}

int main() {
    cout << boolalpha; 
    cout << "=== ДЕМОНСТРАЦИЯ РАБОТОСПОСОБНОСТИ КЛАССОВ ===\n\n";

    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<double> dist(1.0, 50.0);

    cout << "1. Создание случайно сгенерированной ломаной (3 вершины, диапазон [1.0, 50.0]):\n";
    Polyline<double> poly1(3, 1.0, 50.0);
    
    cout << "poly1: " << poly1 << "\n";
    cout << "Количество вершин (getSize()): " << poly1.getSize() << "\n";
    cout << "Полная длина ломаной (length()): " << poly1.length() << "\n\n";

    cout << "2. Тест конструктора копирования и операторов [] (Пункт 2):\n";
    Polyline<double> polyCopy(poly1); // Конструктор копирования
    cout << "polyCopy (копия poly1): " << polyCopy << "\n";
    
    cout << "Чтение первой вершины poly1[0]: " << poly1[0] << "\n";
    polyCopy[0] = Point<double>(99.9, 99.9); // Запись через неконстантный оператор []
    cout << "polyCopy после изменения polyCopy[0]: " << polyCopy << "\n";
    cout << "Проверка глубокого копирования (poly1 не изменился): " << poly1 << "\n\n";

    cout << "3. Тест оператора присваивания (Пункт 2):\n";
    Polyline<double> polyAssign;
    polyAssign = poly1;
    cout << "polyAssign после присваивания poly1: " << polyAssign << "\n\n";

    cout << "4. Тест операторов сравнения == и != (с точностью EPS = " << Point<double>::EPS << "):\n";
    cout << "poly1 == polyAssign? " << (poly1 == polyAssign) << " (должно быть true)\n";
    cout << "poly1 != polyCopy? " << (poly1 != polyCopy) << " (должно быть true)\n\n";

    cout << "5. Тест методов модификации и операторов конкатенации:\n";
    Point<double> randomPoint(dist(gen), dist(gen));
    cout << "Случайная добавляемая точка: " << randomPoint << "\n";
    
    Polyline<double> polyPlusEnd = poly1 + randomPoint;     // Ломаная + вершина
    Polyline<double> polyPlusStart = randomPoint + poly1;   // Вершина + ломаная
    Polyline<double> polyConcat = polyPlusEnd + polyPlusStart; // Ломаная + ломаная

    cout << "Ломаная + точка (в конец): " << polyPlusEnd << "\n";
    cout << "Точка + ломаная (в начало): " << polyPlusStart << "\n";
    cout << "Конкатенация двух ломаных: " << polyConcat << "\n\n";

    cout << "6. Тест генерации исключений при некорректных аргументах:\n";
    try {
        size_t invalidIndex = poly1.getSize() + 10;
        cout << "Попытка обратиться по несуществующему индексу " << invalidIndex << "...\n";
        cout << poly1[invalidIndex] << endl;
    } 
    catch (const out_of_range& e) {
        cout << "Успешно перехвачено исключение через stdexcept: " << e.what() << "\n\n";
    }

    cout << "7. Тестирование решения задачи (Прямоугольная трапеция):\n";
    double a = 3.0, b = 6.0, h = 4.0;
    Point<double> startTrap(0.0, 0.0);
    
    Polyline<double> trapezoid = createTrapezoidPolyline(a, b, h, startTrap);
    cout << "Параметры: a=" << a << ", b=" << b << ", h=" << h << ", старт=" << startTrap << "\n";
    cout << "Вершины трапеции: " << trapezoid << "\n";
    cout << "Периметр трапеции: " << trapezoid.length() << " (Математически должно быть 4+3+6+5 = 18)\n\n";

    cout << "8. Краткий тест шаблонной совместимости с std::complex:\n";
    Point<complex<double>> compStart({0.0, 0.0}, {0.0, 0.0});
    complex<double> c_a(3.0, 0.0), c_b(6.0, 0.0), c_h(4.0, 0.0);
    
    Polyline<complex<double>> complexTrap = createTrapezoidPolyline(c_a, c_b, c_h, compStart);
    cout << "Вершины комплексной трапеции: " << complexTrap << "\n";
    cout << "Длина комплексной ломаной: " << complexTrap.length() << "\n\n";

    cout << "========================================================\n";
    cout << "Все проверки успешно завершены, ресурсы освобождены автоматически (RAII).\n";

    return 0;
}