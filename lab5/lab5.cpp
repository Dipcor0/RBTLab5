#include <iostream> // Подключение ввод/вывод,
#include <ctime> // для работы с временем и датой

#include <vector>
#include <string>
#include <map>

#include <algorithm> // набор алгоритмов для работы с контейнерами, например, std::sort, std::reverse, std::min 
#include <chrono> // инструменты для работы со временем и задержками

#include <fstream>
#include <sstream>

using namespace std;


const string logo_tasks = "=== ЛАБОРАТОРНАЯ РАБОТА 5 ===\n"
"Задача 1. Дневник настроения\n"
"Задача 2. Умный список дел\n"
"Задача 3. Персональный счетчик калорий\n"
"Задача 4. Текстовый шифратор сообщений\n"
"Задача 5. Система сохранения игрового прогресса\n"
"Задача 6. Погодный дневник с анализом\n"
"0. Выход\n"
"Выберите задачу: ";


const string mes_after_task = "Задача завершена.\n1. Выполнить задачу еще раз\n2. Вернуться в главное меню\nВыберите действие: ";
const string mes_error_int = "Неверный ввод. Пожалуйста, введите целое число: ";
const string mes_error_float = "Неверный ввод. Пожалуйста, введите число: ";
int action;


string rusUpper = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
string rusLower = "абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
string engUpper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
string engLower = "abcdefghijklmnopqrstuvwxyz";



void clean_cin() {
    // Очистка флагов ошибок потока
    cin.clear();
    // суть этого блока в том, что идет проверка есть ли символы в буфере, и если
    // они есть, их удаляют
    if (cin.rdbuf()->in_avail() > 0) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
void secure_cin_int(int* uk) {
    clean_cin();
    while (!(std::cin >> *uk)) {
        cout << mes_error_int;
        clean_cin();
    }
    clean_cin();
}
void secure_cin_float(float* uk) {
    clean_cin();
    while (!(std::cin >> *uk)) {
        cout << mes_error_float;
        clean_cin();
    }
    clean_cin();
}
bool repeat_task() {
    while (true) {
        cout << mes_after_task;
        secure_cin_int(&action);
        cout << endl;
        if (action == 1) {
            return true;
        }
        else if (action == 2) {
            return false;
        }
        else {
            cout << "Введите определенное действие!\n";
        }
    }
}
string get_clear_line(string& line) {
    string clear;

    int index = 0;
    while (true) {
        if (line[index] != ' ') {
            break;
        }
        index++;
    }

    for (int i = index; i < line.size(); i++) {
        if (line[i] != ' ') {
            clear += line[i];
        }
        else if (line[i] == ' ' && i + 1 < line.size() && line[i + 1] != ' ') {
            clear += line[i];
        }
    }
    return clear;
}




struct Mood {
    tm date;
    int value;
    string comment;
};
class MoodDiary {
private:
    map<time_t, map<time_t, vector<Mood>>> data;
    string fileName = "SaveMoodDiary.csv";
    map<int, int> moodCounter = { {1, 0}, {2, 0}, {3, 0}, {4, 0}, {5,0} };

    void load() {
        ifstream file(fileName);
        if (!file.is_open()) {
            // Файл не существует — создаём пустой
            ofstream createFile(fileName, ios::app);
            if (createFile.is_open()) {
                createFile << "date;time;value;com" << std::endl;
                createFile.close();
                std::cout << "Файл " << fileName << " создан." << std::endl;
            }
            else {
                std::cerr << "Не удалось создать файл!" << std::endl;
            }
        }
        else {
            // Файл существует — можно читать его содержимое
            string line;
            while (getline(file, line)) {
                stringstream ss(line);
                string date, time, value, comment;
                getline(ss, date, ';');
                getline(ss, time, ';');
                getline(ss, value, ';');
                getline(ss, comment, ';');
                //cout << date << " " << time << " " << value << " " << comment << endl;
                /*std::cout << "Дата: " << date << std::endl;
                std::cout << "Время: " << time << std::endl;
                std::cout << "Оценка: " << value << std::endl;
                std::cout << "Комментарий: " << comment << std::endl;*/
                try {
                    tm n = {};

                    std::stringstream ss(date);
                    std::string part;

                    std::getline(ss, part, '.');
                    n.tm_mday = stoi(part);
                    std::getline(ss, part, '.');
                    n.tm_mon = stoi(part) - 1;
                    std::getline(ss, part, '.');
                    n.tm_year = std::stoi(part) - 1900;

                    std::stringstream sss(time);
                    std::getline(sss, part, ':'); 
                    n.tm_hour = std::stoi(part);
                    std::getline(sss, part, ':'); 
                    n.tm_min = std::stoi(part);

                    n.tm_sec = 0;      // Секунды = 0
                    n.tm_isdst = -1;   // Автоопределение летнего времени
                    
                    tm m = n;
                    if (mktime(&m) == (time_t)-1) {
                        cout << "Дата не корректна!\n";
                    }
                    else {
                        /*cout << n.tm_mday << " " << n.tm_mon << " " << n.tm_year << endl;
                        cout << n.tm_hour << " " << n.tm_min << endl;*/
                        mktime(&n);
                        addNote(n, stoi(value), comment, 0);
                    }
                    
                }
                catch (...){
                    if (date != "date") {
                        cout << "Ошибка добавления!\n";
                    }
                }
                line.clear();

            }
            cout << "Файл " << fileName << " загружен." << std::endl;
        }
        file.close();
    }

    void save(Mood& note) {
        ofstream file(fileName, ios::app);
        file << (note.date.tm_mday < 10 ? "0" : "") << note.date.tm_mday << "."
            << (note.date.tm_mon + 1 < 10 ? "0" : "") << (note.date.tm_mon + 1) << "."
            << (1900 + note.date.tm_year) << ";";
        file << (note.date.tm_hour < 10 ? "0" : "") << note.date.tm_hour << ":"
            << (note.date.tm_min < 10 ? "0" : "") << note.date.tm_min << ";";
        file << note.value << ";";
        file << note.comment << endl;
        file.close();
    }


public:
    MoodDiary() {
        load();
    }

    void addNote(tm& date, int value, const string& com, int flag_save) {
        moodCounter[value]++;

        Mood m;
        m.date = date;
        m.value = value;
        m.comment = com;

        //cout << date.tm_mday << " " << date.tm_mon << " " << date.tm_year << endl;
        //cout << date.tm_hour << " " << date.tm_min << endl;

        bool flag_add = false;
        for (auto it = data.begin(); it != data.end(); ++it) {
            time_t sec = mktime(&date);
            //cout << mktime(&date) << endl;

            if (it->first <= sec && sec < (it->first + 7 * 24 * 60 * 60)) {
                flag_add = true;
                //cout << "+++" << endl;

                time_t timetarget = sec - date.tm_sec - date.tm_min * 60 - date.tm_hour * 60 * 60;
                it->second[timetarget].push_back(m);
                break;
            }
        }
        //cout << date.tm_mday << " " << date.tm_mon << " " << date.tm_year << endl;
        //cout << date.tm_hour << " " << date.tm_min << endl;
        if (!flag_add) {
            
            int date_num = date.tm_wday;
            //cout << date_num << " "<<date.tm_mday << endl;
            time_t t1, timetarget = mktime(&date) - date.tm_sec - date.tm_min * 60 - date.tm_hour * 60 * 60;
            //cout << mktime(&date) << endl;
            if (date_num == 0) {
                t1 = timetarget - 24 * 60 * 60 * 6;
            }
            else {
                t1 = timetarget - (24 * 60 * 60 * (date_num - 1));
            }
            vector<Mood> v;
            v.push_back(m);

            //cout << t1<<" ! " << timetarget << endl;
            data[t1][timetarget] = v;

            //--------
            //tm day;
            //localtime_s(&day, &t1);
            //cout << t1 << endl;
            //cout << day.tm_mday << " " << day.tm_mon << " " << day.tm_year + 1900 << "   " << day.tm_hour << ":" << day.tm_min << endl;
            //cout << data[t1][0].date.tm_mday << " " << data[t1][0].date.tm_mon << " " << data[t1][0].date.tm_year + 1900 << "   " << data[t1][0].date.tm_hour << ":" << data[t1][0].date.tm_min << endl;
            //cout << data[t1][0].value << " - " << data[t1][0].comment << endl;

            //cout << "Дата: " << (m.date.tm_mday < 10 ? "0" : "") << m.date.tm_mday << "."
            //                 << (m.date.tm_mon + 1 < 10 ? "0" : "") << (m.date.tm_mon + 1) << "."
            //                 << (1900 + m.date.tm_year) << " ";
            //cout << "Время: ";

            //cout << m.value << endl << m.comment << endl;
            //std::cout << "Сегодняшняя дата и время: "
            //    << (m.date.tm_mday < 10 ? "0" : "") << m.date.tm_mday << "."
            //    << (m.date.tm_mon + 1 < 10 ? "0" : "") << (m.date.tm_mon + 1) << "."
            //    << (1900 + m.date.tm_year) << " "
            //    << (m.date.tm_hour < 10 ? "0" : "") << m.date.tm_hour << ":"
            //    << (m.date.tm_min < 10 ? "0" : "") << m.date.tm_min << ":"
            //    << (m.date.tm_sec < 10 ? "0" : "") << m.date.tm_sec << std::endl;
        }

        if (flag_save == 1) {
            save(m);
            cout << "Заметка добавлена!\n";
        }        
    }
    void showNotesDay(tm& date) {
        //cout << "Доступные периоды:\n";
        //int i = 1;
        //for (const auto& pair : data) {
        //    tm d1, d2;
        //    time_t t2 = pair.first + 6 * 24 * 60 * 60;
        //    localtime_s(&d1, &pair.first);
        //    localtime_s(&d2, &t2);
        //    //<< "   " << d1.tm_hour << ":" << d1.tm_min
        //    cout << i << ". " << d1.tm_mday << " " << d1.tm_mon << " " << d1.tm_year + 1900 << " - ";
        //    cout << d2.tm_mday << " " << d2.tm_mon << " " << d2.tm_year + 1900 << endl;
        //    i++;
        //}
        bool flag = false;
        for (const auto& pair : data) {
            time_t t2 = pair.first + 7 * 24 * 60 * 60;
            time_t target = mktime(&date);
            time_t target_s = target - date.tm_sec - date.tm_min * 60 - date.tm_hour * 60 * 60;

            //cout << pair.first << endl;
            if (pair.first <= target && target < t2) {
                for (const auto& pair_week : pair.second) {
                    if (pair_week.first == target_s) {
                        for (const auto& day : pair_week.second) {
                            flag = true;
                            cout << "Дата: " << (day.date.tm_mday < 10 ? "0" : "") << day.date.tm_mday << "."
                                  << (day.date.tm_mon + 1 < 10 ? "0" : "") << (day.date.tm_mon + 1) << "."
                                   << (1900 + day.date.tm_year) << " ";
                            cout << (day.date.tm_hour < 10 ? "0" : "") << day.date.tm_hour << ":"
                                 << (day.date.tm_min < 10 ? "0" : "") << day.date.tm_min << " - ";
                            cout << "Оценка: " << day.value << " - ";
                            cout << "Комментарий: " << day.comment << endl;
                        }
                        break;
                    }
                }
                break;
            }
        }
        if (!flag) {
            cout << "Записей за этот день нет!\n";
        }
    }
    void showStatisticsWeek() {
        vector<time_t> keys;
        for (const auto& pair : data) {
            keys.push_back(pair.first);
        }
        sort(keys.begin(), keys.end());
        reverse(keys.begin(), keys.end());

        for (const time_t k : keys) {
            float summa = 0, counter = 0;
            for (const auto& pair_day : data[k]) {
                for (const auto& day : pair_day.second) {
                    summa += day.value;
                    counter++;
                }
            }

            tm mon, sat;
            time_t time_sat = k + 6 * 24 * 60 * 60;
            localtime_s(&mon, &k);
            localtime_s(&sat, &time_sat);
            cout << "Период: ";
            cout << (mon.tm_mday < 10 ? "0" : "") << mon.tm_mday << "."
                << (mon.tm_mon + 1 < 10 ? "0" : "") << (mon.tm_mon + 1) << "."
                << (1900 + mon.tm_year) << " - ";
            cout << (sat.tm_mday < 10 ? "0" : "") << sat.tm_mday << "."
                << (sat.tm_mon + 1 < 10 ? "0" : "") << (sat.tm_mon + 1) << "."
                << (1900 + sat.tm_year) << " ";

            cout << "Ср.настроение: " << summa / counter << endl;
        }
    }
    void showFrequentMood() {
        int maximum = 0;
        for (const auto& p : moodCounter) {
            if (maximum < p.second) {
                maximum = p.second;
            }
        }
        cout << "Самое популярное настроение: ";
        for (const auto& p : moodCounter) {
            if (p.second == maximum) {
                cout << p.first << " ";
            }
        }
        cout << endl;
    }

    void showAll() {
        for (const auto& pair : data) {
            cout << pair.first << endl;
            for (const auto& pair2 : pair.second) {
                cout << "   " << pair.first << endl;
                for (const auto& p : pair2.second) {
                    cout<<"      " << p.comment << " " << p.value << endl;
                }
            }
        }
    }
};
void task1() {

    MoodDiary md;

    tm d1, d2, d3;
    auto now = chrono::system_clock::now();

    time_t now_c1 = chrono::system_clock::to_time_t(now);
    time_t now_c2 = now_c1 + 24 * 60 * 60;
    time_t now_c3 = now_c1 + 3 * 24 * 60 * 60;

    localtime_s(&d1, &now_c1); // Для Windows
    localtime_s(&d2, &now_c2);
    localtime_s(&d3, &now_c3);


    //md.addNote(d1, 1, "q1", 1);
    //md.addNote(d1, 5, "q2", 1);
    // 
    //md.addNote(d2, 3, "q3", 1);
    //md.addNote(d2, 1, "q4", 1);
    //md.addNote(d2, 1, "q5", 1);
    // 
    //md.addNote(d3, 5, "q6", 1);
    //md.addNote(d3, 5, "q7", 1);
    //md.addNote(d3, 5, "q8", 1);
    int choice;
    while (true) {
        cout << "\nВыберите действие:\n";
        cout << "1. Добавить запись\n";
        cout << "2. Просмотреть записи за день\n";
        cout << "3. Среднее настроение за неделю\n";
        cout << "4. Самое частое настроение\n";
        cout << "0. Выход\n";
        cout << "Введите номер: ";
        secure_cin_int(&choice);

        switch (choice) {
        case 1: {
            tm date = {};
            int value;
            string comment;

            int d, m, y, hh, mm;
            cout << "Введите дату (день месяц год)(через пробел): ";
            while (!(cin >> d >> m >> y)) {
                cout << "Ошибка ввода! Введите корректные числа для даты: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }
            if (d < 1 || d > 31 || m < 1 || m > 12 || y < 1900 || y > 2100) {
                cout << "Некорректная дата!\n";
                cin.ignore();
                break;
            }
            date.tm_mday = d;
            date.tm_mon = m - 1;
            date.tm_year = y - 1900;

            cout << "Введите время (часы минуты)(через пробел): ";
            while (!(cin >> hh >> mm)) {
                cout << "Ошибка ввода! Введите корректные числа для времени: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }
            if (hh < 0 || hh > 23 || mm < 0 || mm > 59) {
                cout << "Некорректное время!\n";
                cin.ignore();
                break;
            }
            date.tm_hour = hh;
            date.tm_min = mm;
            date.tm_sec = 0;

            cout << "Введите настроение (1-5): ";
            while (!(cin >> value)) {
                cout << "Ошибка ввода! Введите число для настроения: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }
            if (value < 1 || value > 5) {
                cout << "Некорректное значение настроения!\n";
                cin.ignore();
                break;
            }
            cin.ignore();

            cout << "Введите комментарий: ";
            getline(cin, comment);

            md.addNote(date, value, comment, 1);
            break;
        }
        case 2: {
            tm date = {};
            int d, m, y;
            cout << "Введите дату (день месяц год): ";
            while (!(cin >> d >> m >> y)) {
                cout << "Ошибка ввода! Введите корректные числа для даты: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }
            if (d < 1 || d > 31 || m < 1 || m > 12 || y < 1900 || y > 2100) {
                cout << "Некорректная дата!\n";
                cin.ignore();
                break;
            }
            date.tm_mday = d;
            date.tm_mon = m - 1;
            date.tm_year = y - 1900;

            // Проверка корректности даты через mktime
            tm temp = date;
            //cout << mktime(&temp) << endl;
            if (mktime(&temp) == (time_t)-1) {
                cout << "Некорректная дата!\n";
                cin.ignore();
                break;
            }

            md.showNotesDay(date);
            break;
        }
        case 3:
            md.showStatisticsWeek();
            break;
        case 4:
            md.showFrequentMood();
            break;
        case 0:
            cout << "Выход...\n";
            return;
        default:
            cout << "Неверный номер!\n";
        }
    }
    md.showNotesDay(d1);
    md.showNotesDay(d2);
    md.showNotesDay(d3);
    md.showStatisticsWeek();

    md.showFrequentMood();

    md.showAll();
}
//Структура tm содержит следующие поля :
//tm_sec — секунды(0–61)
//tm_min — минуты(0–59)
//tm_hour — часы(0–23)
//tm_mday — день месяца(1–31)
//tm_mon — месяц(0–11, где 0 — январь)
//tm_year — год(с 1900 года)
//tm_wday — день недели(0–6, где 0 — воскресенье)
//tm_yday — день года(0–365)
//tm_isdst — флаг летнего времени​




struct Task {
    string title;
    int priority;
    tm deadline;
    bool completed;

    Task(const string& t, int p, const tm& d)
        : title(t), priority(p), deadline(d), completed(false) {
    }
};
class ToDoList {
private:
    std::vector<Task> tasks;
    string fileName = "SaveToDoList.csv";

    void load() {
        ifstream file(fileName);
        if (!file.is_open()) {
            cout << "Файл задач не найден. Создаётся новый файл." << endl;
            ofstream createFile("SaveToDoList.csv");
            if (createFile.is_open()) {
                createFile << "title;priority;deadline_date;deadline_time;completed" << endl;
                createFile.close();
            }
            else {
                cerr << "Не удалось создать файл." << endl;
            }
            return;
        }

        string line;
        getline(file, line); // Пропускаем заголовок

        while (getline(file, line)) {
            stringstream ss(line);
            string title, deadline_date, deadline_time, completedStr;
            int priority;
            bool completed;
            tm deadline_tm = {};

            getline(ss, title, ';');
            if (!(ss >> priority)) {
                cout << "Ошибка: некорректное значение priority в строке: " << line << endl;
                continue; // пропускаем некорректную строку
            }
            ss.ignore();
            getline(ss, deadline_date, ';');
            getline(ss, deadline_time, ';');
            if (!(ss >> completed)) {
                cout << "Ошибка: некорректное значение completed в строке: " << line << endl;
                continue; // пропускаем некорректную строку
            }
            ss.ignore();

            // парсинг даты и времени
            stringstream ss_date(deadline_date);
            string part;
            if (!(getline(ss_date, part, '.') && !part.empty())) {
                cout << "Ошибка: некорректная дата в строке: " << line << endl;
                continue;
            }
            deadline_tm.tm_mday = stoi(part);

            if (!(getline(ss_date, part, '.') && !part.empty())) {
                cout << "Ошибка: некорректная дата в строке: " << line << endl;
                continue;
            }
            deadline_tm.tm_mon = stoi(part) - 1;

            if (!(getline(ss_date, part) && !part.empty())) {
                cout << "Ошибка: некорректная дата в строке: " << line << endl;
                continue;
            }
            deadline_tm.tm_year = stoi(part) - 1900;

            stringstream ss_time(deadline_time);
            if (!(getline(ss_time, part, ':') && !part.empty())) {
                cout << "Ошибка: некорректное время в строке: " << line << endl;
                continue;
            }
            deadline_tm.tm_hour = stoi(part);
            if (!(getline(ss_time, part) && !part.empty())) {
                cout << "Ошибка: некорректное время в строке: " << line << endl;
                continue;
            }
            deadline_tm.tm_min = stoi(part);

            deadline_tm.tm_sec = 0;
            deadline_tm.tm_isdst = -1;

            tasks.emplace_back(title, priority, deadline_tm);
            tasks.back().completed = completed;
        }


        file.close();
        cout << "Задачи загружены из файла SaveToDoList.csv" << endl;
    }

    void save() {
        ofstream file(fileName);
        if (!file.is_open()) {
            cerr << "Не удалось открыть файл для сохранения!" << endl;
            return;
        }

        // Заголовок
        file << "title;priority;deadline_date;deadline_time;completed" << endl;

        for (const auto& task : tasks) {
            file << task.title << ";"
                << task.priority << ";"
                << task.deadline.tm_mday << "."
                << (task.deadline.tm_mon + 1) << "."
                << (task.deadline.tm_year + 1900) << ";"
                << task.deadline.tm_hour << ":"
                << task.deadline.tm_min << ";"
                << task.completed << endl;
        }

        file.close();
        //cout << "Задачи сохранены в файл SaveToDoList.csv" << endl;
    }

public:
    ToDoList() {
        load();
    }

    void addTask(const string& title, int priority, const tm& deadline) {
        tasks.emplace_back(title, priority, deadline);
        cout << "Задача добавлена!\n";
        save();
    }

    void completeTask() {
        vector<Task> active;
        vector<int> indexs;
        time_t now = time(nullptr);

        int i = 0;
        for (auto& task : tasks) {
            if (!task.completed && mktime(&task.deadline) >= now) {
                active.push_back(task);
                indexs.push_back(i);
                //cout << i << " ";
            }
            i++;
        }
        //cout << endl;
        //sort(active.begin(), active.end(), [](Task& a, Task& b) {
        //    return mktime(&a.deadline) < mktime(&b.deadline);
        //    });

        cout << "=== Активные задачи ===\n";
        if (active.empty()) {
            cout << "Пока нет активных задач.\n";
        }
        else {
            for (size_t i = 0; i < active.size(); ++i) {
                cout << (i + 1) << ". " << active[i].title
                    << " (срок: " << active[i].deadline.tm_mday << "."
                    << (active[i].deadline.tm_mon + 1) << "."
                    << (active[i].deadline.tm_year + 1900) << " "
                    << active[i].deadline.tm_hour << ":" 
                    << (active[i].deadline.tm_min < 10 ? "0" : "") << active[i].deadline.tm_min << ")\n";
            }
        }
        //i = 0;
        //for (auto& task : tasks) {
        //    cout << i << " " << task.title << " " << task.completed << endl;
        //    i++;
        //}

        if (!active.empty()) {
            int num;
            cout << "Введите номер задачи: ";
            secure_cin_int(&num);
            //cout << num << endl;
            if (num > 0 && num <= indexs.size()) {
                tasks[indexs[num - 1]].completed = true;
                cout << "Задача завершена!\n";
            }
            else {
                cout << "Неверный номер!\n";
            }
            save();
        }
    }

    void removeTask() {
        vector<Task> active, expired, completed;

        time_t now = time(nullptr);

        for (auto& task : tasks) {
            time_t task_time = mktime(&task.deadline);
            if (task.completed) {
                completed.push_back(task);
            }
            else if (task_time < now) {
                expired.push_back(task);
            }
            else {
                active.push_back(task);
            }
        }

        int i_g = 0;
        bool flag1 = false, flag2 = false, flag3 = false;
        cout << endl;

        cout << "=== Активные задачи ===\n";
        if (active.empty()) {
            cout << "Пока нет активных задач.\n";
        }
        else {
            for (size_t i = 0; i < active.size(); ++i) {
                cout << (i_g++ + 1) << ". " << active[i].title
                    << " (срок: " << active[i].deadline.tm_mday << "."
                    << (active[i].deadline.tm_mon + 1) << "."
                    << (active[i].deadline.tm_year + 1900) << " "
                    << active[i].deadline.tm_hour << ":"
                    << (active[i].deadline.tm_min < 10 ? "0" : "") << active[i].deadline.tm_min << ")\n";
            }
        }

        cout << "=== Просроченные задачи ===\n";
        if (expired.empty()) {
            cout << "Пока нет просроченных задач.\n";
        }
        else {
            for (size_t i = 0; i < expired.size(); ++i) {
                cout << (i_g++ + 1) << ". " << expired[i].title
                    << " (срок: " << expired[i].deadline.tm_mday << "."
                    << (expired[i].deadline.tm_mon + 1) << "."
                    << (expired[i].deadline.tm_year + 1900) << " "
                    << expired[i].deadline.tm_hour << ":"
                    << (expired[i].deadline.tm_min < 10 ? "0" : "") << expired[i].deadline.tm_min << ")\n";
            }
        }

        cout << "=== Выполненные задачи ===\n";
        if (completed.empty()) {
            cout << "Пока нет выполненных задач.\n";
        }
        else {
            for (size_t i = 0; i < completed.size(); ++i) {
                cout << (i_g++ + 1) << ". " << completed[i].title
                    << " (срок: " << completed[i].deadline.tm_mday << "."
                    << (completed[i].deadline.tm_mon + 1) << "."
                    << (completed[i].deadline.tm_year + 1900) << " "
                    << completed[i].deadline.tm_hour << ":"
                    << (completed[i].deadline.tm_min < 10 ? "0" : "") << completed[i].deadline.tm_min << ")\n";
            }
        }

        if (!tasks.empty()) {
            int num;
            cout << "Введите номер задачи: ";
            secure_cin_int(&num);
            //cout << num << endl;
            if (num > 0 && num <= tasks.size()) {
                tasks.erase(tasks.begin() + num - 1);
                cout << "Задача удалена!\n";
                save();
            }
            else {
                cout << "Неверный номер!\n";
            }
        }
    }
    void showAllTasks() {
        vector<Task> active, expired, completed;

        time_t now = time(nullptr);

        for (auto& task : tasks) {
            time_t task_time = mktime(&task.deadline);
            if (task.completed) {
                completed.push_back(task);
            }
            else if (task_time < now) {
                expired.push_back(task);
            }
            else {
                active.push_back(task);
            }
        }

        // Сортировка по сроку выполнения (по возрастанию)
        auto sortByDeadline = [](Task& a, Task& b) { return mktime(&a.deadline) < mktime(&b.deadline); };
        sort(active.begin(), active.end(), sortByDeadline);
        sort(expired.begin(), expired.end(), sortByDeadline);
        sort(completed.begin(), completed.end(), sortByDeadline);

        bool flag1 = false, flag2 = false, flag3 = false;
        cout << endl;
        cout << "=== Активные задачи ===\n";
        for (const auto& task : active) {
            flag1 = true;
            cout << "Задача: " << task.title << ", Приоритет: " << task.priority << ", Срок: "
                << (task.deadline.tm_mday < 10 ? "0" : "") << task.deadline.tm_mday << "."
                << (task.deadline.tm_mon + 1 < 10 ? "0" : "") << (task.deadline.tm_mon + 1) << "."
                << (task.deadline.tm_year + 1900)
                << " " << (task.deadline.tm_hour < 10 ? "0" : "") << task.deadline.tm_hour << ":"
                << (task.deadline.tm_min < 10 ? "0" : "") << task.deadline.tm_min
                << endl;
        }
        if (!flag1) {
            cout << "Пока задач нет\n";
        }

        cout << "\n=== Просроченные задачи ===\n";
        for (const auto& task : expired) {
            flag2 = true;
            cout << "Задача: " << task.title << ", Приоритет: " << task.priority << ", Срок: "
                << (task.deadline.tm_mday < 10 ? "0" : "") << task.deadline.tm_mday << "."
                << (task.deadline.tm_mon + 1 < 10 ? "0" : "") << (task.deadline.tm_mon + 1) << "."
                << (task.deadline.tm_year + 1900)
                << " " << (task.deadline.tm_hour < 10 ? "0" : "") << task.deadline.tm_hour << ":"
                << (task.deadline.tm_min < 10 ? "0" : "") << task.deadline.tm_min
                << endl;
        }
        if (!flag2) {
            cout << "Пока задач нет\n";
        }

        cout << "\n=== Выполненные задачи ===\n";
        for (const auto& task : completed) {
            flag3 = true;
            cout << "Задача: " << task.title << ", Приоритет: " << task.priority << ", Срок: "
                << (task.deadline.tm_mday < 10 ? "0" : "") << task.deadline.tm_mday << "."
                << (task.deadline.tm_mon + 1 < 10 ? "0" : "") << (task.deadline.tm_mon + 1) << "."
                << (task.deadline.tm_year + 1900)
                << " " << (task.deadline.tm_hour < 10 ? "0" : "") << task.deadline.tm_hour << ":"
                << (task.deadline.tm_min < 10 ? "0" : "") << task.deadline.tm_min
                << endl;
        }
        if (!flag3) {
            cout << "Пока задач нет\n";
        }
    }
};
void task2() {
    ToDoList todo;
    int choice;
    while (true) {
        cout << "\n============================== Меню ToDoList ==============================\n";
        cout << "1. Добавить задачу\n";
        cout << "2. Отметить задачу выполненной\n";
        cout << "3. Удалить задачу\n";
        cout << "4. Показать все задачи\n";
        cout << "0. Выход\n";
        cout << "===========================================================================\n";
        cout << "Выберите действие: ";
        secure_cin_int(&choice);

        switch (choice) {
        case 1: {
            string title;
            int priority;
            tm deadline = {};

            cout << "Введите название: ";
            getline(cin, title);

            cout << "Приоритет (1-5): ";
            secure_cin_int(&priority);
            if (priority < 1 || priority > 5) {
                cout << "Ошибка: введите число от 1 до 5: ";
                break;
            }

            int day, month, year;
            cout << "Дата (дд мм гггг): ";
            if (!(cin >> day >> month >> year) ||
                day < 1 || day > 31 ||
                month < 1 || month > 12 ||
                year < 1900 || year > 2100) {
                cout << "Ошибка: введите корректную дату (дд мм гггг): ";
                cin.clear();
                cin.ignore(10000, '\n');
                break;
            }

            int hour, minute;
            cout << "Время (чч мм): ";
            if (!(cin >> hour >> minute) ||
                hour < 0 || hour > 23 ||
                minute < 0 || minute > 59) {
                cout << "Ошибка: введите корректное время (чч мм): ";
                cin.clear();
                cin.ignore(10000, '\n');
                break;
            }

            // Проверка на прошедшую дату
            time_t now = time(nullptr);
            tm check_tm = {};
            check_tm.tm_mday = day;
            check_tm.tm_mon = month - 1;
            check_tm.tm_year = year - 1900;
            check_tm.tm_hour = hour;
            check_tm.tm_min = minute;
            check_tm.tm_sec = 0;
            check_tm.tm_isdst = -1;

            time_t input_time = mktime(&check_tm);

            if (input_time < now) {
                cout << "Ошибка: нельзя добавить задачу с прошедшим сроком.\n";
                break;
            }

            deadline.tm_mday = day;
            deadline.tm_mon = month - 1;
            deadline.tm_year = year - 1900;
            deadline.tm_hour = hour;
            deadline.tm_min = minute;
            deadline.tm_sec = 0;
            deadline.tm_isdst = -1;

            todo.addTask(title, priority, deadline);
            break;

        }
        case 2:
            todo.completeTask();
            break;
        case 3: {
            todo.removeTask();
            break;
        }
        case 4:
            todo.showAllTasks();
            break;
        case 0:
            cout << "До свидания!\n";
            return;
        default:
            cout << "Некорректный выбор. Попробуйте снова.\n";
        }
    }
}




struct Food {
    string title;
    int calor;
    tm time;
};
class FoodDiary {
private:
    vector<Food> today;
    vector<Food> yesterday;
    string fileName = "SaveFoodDiary.csv";
    int limit = 200;

    int getTodayCalories() {
        int sum = 0;
        for (const auto& food : today) {
            sum += food.calor;
        }
        return sum;
    }

    int getYesterdayCalories() {
        int sum = 0;
        for (const auto& food : yesterday) {
            sum += food.calor;
        }
        return sum;
    }

    void save() {
        ifstream checkFile(fileName);
        if (!checkFile.is_open()) {
            ofstream createFile(fileName);
            createFile.close();
            cout << "Файл " << fileName << " был создан." << endl;
        }
        else {
            checkFile.close();
        }

        ofstream out(fileName);
        out << "title;calor;date;time;limit\n";
        for (const auto& food : today) {
            char date_buffer[11];
            char time_buffer[9];
            strftime(date_buffer, 11, "%Y-%m-%d", &food.time);
            strftime(time_buffer, 9, "%H:%M:%S", &food.time);
            out << food.title << ";" << food.calor << ";" << date_buffer << ";" << time_buffer << ";" << limit << "\n";
        }
        for (const auto& food : yesterday) {
            char date_buffer[11];
            char time_buffer[9];
            strftime(date_buffer, 11, "%Y-%m-%d", &food.time);
            strftime(time_buffer, 9, "%H:%M:%S", &food.time);
            out << food.title << ";" << food.calor << ";" << date_buffer << ";" << time_buffer << ";" << limit << "\n";
        }
        out.close();
        //cout << "Данные успешно сохранены в файл " << fileName << endl;
    }

    void load() {
        ifstream in(fileName);
        if (!in.is_open()) {
            ofstream createFile(fileName);
            createFile.close();
            cout << "Файл " << fileName << " был создан." << endl;
            return;
        }

        string line;
        // Пропускаем заголовки
        getline(in, line);

        // Получаем текущее время в виде time_t
        time_t now = time(nullptr);
        time_t yes = now - 24 * 60 * 60;
        tm current_time, yes_time;
        localtime_s(&current_time, &now);
        localtime_s(&yes_time, &yes);

        //cout << "!" << endl;
        while (getline(in, line)) {
            stringstream ss(line);
            string title, calorStr, dateStr, timeStr, limitStr;
            getline(ss, title, ';');
            getline(ss, calorStr, ';');
            getline(ss, dateStr, ';');
            getline(ss, timeStr, ';');
            getline(ss, limitStr, ';');

            Food f;
            f.title = title;
            f.calor = stoi(calorStr);

            tm t = {};
            char dash, colon;

            stringstream dateStream(dateStr);
            int d, m, y;
            dateStream >> d;
            dateStream >> dash;
            dateStream >> m;
            dateStream >> dash;
            dateStream >> y;
            //cout << y << " " << m << " " << d << endl;
            t.tm_mday = y;
            t.tm_mon = m;
            t.tm_year = d;
            

            stringstream timeStream(timeStr);
            timeStream >> t.tm_hour;
            timeStream >> colon;
            timeStream >> t.tm_min;
            timeStream >> colon;
            timeStream >> t.tm_sec;
            //cout << t.tm_hour << " " << t.tm_min << " " << t.tm_sec << endl;
            //cout << endl;

            t.tm_year -= 1900;
            t.tm_mon -= 1;

            f.time = t;

            //cout << (current_time.tm_mday == t.tm_mday) << " "
            //    << (current_time.tm_mon == t.tm_mon) << " "
            //    << (current_time.tm_year == t.tm_year) << endl;

            //cout << (yes_time.tm_mday == t.tm_mday) << " "
            //    << (yes_time.tm_mon == t.tm_mon) << " "
            //    << (yes_time.tm_year == t.tm_year) << endl;

            if (current_time.tm_mday == t.tm_mday &&
                current_time.tm_mon == t.tm_mon &&
                current_time.tm_year == t.tm_year) {
                today.push_back(f);
                limit == stoi(limitStr);
            }
            else if (yes_time.tm_mday == t.tm_mday &&
                yes_time.tm_mon == t.tm_mon &&
                yes_time.tm_year == t.tm_year) {
                yesterday.push_back(f);
            }
           
        }
        in.close();
        //save();
    }
public:
    FoodDiary() {
        load();
    }

    void setLimit(int l) {
        if (l > 0) {
            cout << "\nЛимит изменен с " << limit << " на " << l << endl << endl;
            limit = l;
        }
        else {
            cout << "Нельзя установить не положительный лимит" << endl;
        }

    }

    void addToday(const string& title, int calor, const tm& time) {
        Food f;
        f.title = title;
        f.calor = calor;
        f.time = time;
        today.push_back(f);
        if (getTodayCalories() > limit) {
            cout << "Вы превысили лимит калорий на " << - limit + getTodayCalories()<< endl;
        }
        else {
            cout << "Добавили" << endl;
        }
        save();
    }

    void addYesterday(const string& title, int calor, const tm& time) {
        Food f;
        f.title = title;
        f.calor = calor;
        f.time = time;
        yesterday.push_back(f);
    }

    void showToday() {
        cout << endl;
        cout << "-----Сегодня вы съели-----" << endl;
        if (!today.empty()) {
            for (size_t i = 0; i < today.size(); ++i) {
                cout << i + 1 << ". Название: " << today[i].title << " ";
                cout << "Калории: " << today[i].calor << " ";
                cout << "Время: " << today[i].time.tm_hour << ":" << today[i].time.tm_min << ":" << today[i].time.tm_sec << endl;
                //cout << today[i].time.tm_mday << " " << today[i].time.tm_mon << " " << today[i].time.tm_year << endl;
            }
        }
        else {
            cout << "Пусто" << endl;
        }
        cout << "--------------------------" << endl;
        cout << "Сумма: " << getTodayCalories() << endl;
        if (getTodayCalories() - limit > 0) {
            cout << "Сегодня вы привысили на " << getTodayCalories() - limit << " калорий!" << endl;
        }
        else {
            cout << "Осталось " << limit - getTodayCalories() << " калорий!" << endl;
        }
        cout << endl;
    }

    void showYesterday() {
        cout << endl;
        cout << "-----За вчера вы съели-----" << endl;
        if (!yesterday.empty()) {
            for (size_t i = 0; i < yesterday.size(); ++i) {
                cout << i + 1 << ". Название: " << yesterday[i].title << " ";
                cout << "Калории: " << yesterday[i].calor << " ";
                cout << "Время: " << yesterday[i].time.tm_hour << ":" << yesterday[i].time.tm_min << ":" << yesterday[i].time.tm_sec << endl;
            }
        }
        else {
            cout << "Пусто" << endl;
        }
        cout << "---------------------------" << endl;
        cout << "Сумма: " << getYesterdayCalories() << endl;
        if (getYesterdayCalories() - limit > 0) {
            cout << "Вчера вы привысили на " << getYesterdayCalories() - limit << " калорий!" << endl;
        }
        else {
            cout << "Осталось " << limit - getYesterdayCalories() << " калорий!" << endl;
        }
        cout << endl;
    }
};
int task3() {
    FoodDiary diary;
    int choice = -1;

    while (choice != 0) {
        cout << "Выберите операцию:\n";
        cout << "1. Установить лимит\n";
        cout << "2. Добавить еду за сегодня\n";
        cout << "3. Показать сегодня\n";
        cout << "4. Показать вчера\n";
        cout << "0. Выйти\n";
        cout << "Ваш выбор: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            int limit;
            cout << "Введите лимит калорий: ";
            secure_cin_int(&limit);
            diary.setLimit(limit);
            break;
        }
        case 2: {
            string title;
            int calor;
            time_t now = time(nullptr);
            tm current_time = {};
            localtime_s(&current_time, &now);

            cout << "Введите название продукта: ";
            cin >> ws;
            getline(cin, title);
            cout << "Введите калории: ";
            cin >> calor;
            diary.addToday(title, calor, current_time);
            break;
        }
        case 3:
        {
            //time_t qwe = time(nullptr);
            //qwe -= 24 * 60 * 60;
            //tm asd = {};
            //localtime_s(&asd, &qwe);
            //diary.addYesterday("test", 123, asd);

            diary.showToday();
            break;
        }
        case 4:
            diary.showYesterday();
            break;
        case 0:
            cout << "Выход.\n";
            break;
        default:
            cout << "Неверный выбор, попробуйте снова.\n";
        }
    }
    return 0;
}








void processStrings(const string& inputFile, int shift, bool decrypt) {
    const string pythonScript = "C:\\Users\\aston\\PycharmProjects\\GGProject\\test2.py";
    ifstream file(inputFile);
    if (!file.is_open()) {
        cout << "Ошибка: не удалось открыть файл " << inputFile << endl;
        return;
    }

    string line;
    int actualShift = decrypt ? -shift : shift;

    while (getline(file, line)) {
        string command = "python " + pythonScript + " \"" + line + "\" " + to_string(actualShift);
        cout << "'" << command << "'" << endl;
        system(command.c_str());
    }
    file.close();
}

void task4() {
    const string pythonScript = "C:\\Users\\aston\\PycharmProjects\\GGProject\\test2.py";
    const string resultFile = "encrypted_result.txt";

    while (true) {
        int source;
        cout << "Выберите источник строк:\n";
        cout << "1 - Ввести строки с клавиатуры (введите строки, пустая строка завершит ввод)\n";
        cout << "2 - Загрузить строки из файла (укажите имя файла)\n";
        cout << "0 - Выход из программы\n";
        secure_cin_int(&source);
        if (source == 0) break;
        while (source != 1 && source != 2) {
            cout << "Ошибка: введите 1, 2 или 0 для выхода.\n";
            secure_cin_int(&source);
            if (source == 0) return;
        }

        int shift;
        cout << "Введите сдвиг (целое число): ";
        secure_cin_int(&shift);

        int mode;
        cout << "Выберите режим:\n";
        cout << "1 - Шифрование (строки будут зашифрованы)\n";
        cout << "2 - Дешифрование (строки будут расшифрованы)\n";
        secure_cin_int(&mode);
        while (mode != 1 && mode != 2) {
            cout << "Ошибка: введите 1 или 2.\n";
            secure_cin_int(&mode);
        }
        bool decrypt = (mode == 2);

        // Очистка файла с результатами
        ofstream clearFile(resultFile, ios::trunc);
        clearFile.close();

        if (source == 1) {
            cout << "Введите строки (пустая строка завершит ввод):\n";
            string line;
            while (getline(cin, line) && !line.empty()) {
                string command = "python " + pythonScript + " \"" + line + "\" " + to_string(decrypt ? -shift : shift);
                system(command.c_str());
            }
        }
        else if (source == 2) {
            string filename;
            cout << "Введите имя файла: ";
            cin >> filename;
            processStrings(filename, shift, decrypt);
        }
    }
}




class GuessNumber {
private:
    vector<int> levelsPassed = { 0, 0 ,0 };
    map<string, int> topPlayers;
    vector<int> lastGame = { -1, -1, -1, -1 }; // gnrNum max score choice
    string fileName = "SaveGuessNumber.txt";

    //lastGame:
    //levelsPassed
    //topGamers
    void load() {
        ifstream file(fileName);
        if (file.is_open()) {
            string line;

            while (getline(file, line)) {
                stringstream ss(line);
                string key;
                ss >> key;

                if (key == "lastGame:") {
                    int value;
                    lastGame.clear();
                    while (ss >> value) {
                        lastGame.push_back(value);
                    }
                    if (lastGame.size() != 4) {
                        cout << "Данные об сохранения побиты. Сохранение удалено!\n";
                    }
                }
                else if (key == "levelsPasses:") {
                    int value;
                    levelsPassed.clear();
                    while (ss >> value) {
                        levelsPassed.push_back(value);
                    }
                }
                else if (key == "topPlayers") {
                    string token;
                    //cout << "!!\n";
                    while (ss >> token) {  // разбиваем по пробелам
                        size_t pos = token.find(':');
                        if (pos != string::npos) {
                            string player = token.substr(0, pos);
                            int score = stoi(token.substr(pos + 1));
                            topPlayers[player] = score;
                        }
                    }
                    sortRecords();
                }
            }

            // Вывод для проверки
            //cout << "lastGame: ";
            //for (int x : lastGame) cout << x << " ";
            //cout << "\n";
            //cout << "levelsPasses: ";
            //for (int x : levelsPassed) cout << x << " ";
            //cout << "\n";
            //cout << "topGamers: " << endl;
            //for (const auto& p : topPlayers) {
            //    cout << p.first << ":" << p.second << "; ";
            //}
            //cout << "\n";
            file.close();
        }
        else {
            ofstream newFile(fileName);
            if (newFile.is_open()) {
                cout << "Файл " << fileName <<" создан." << endl;
                newFile.close();
            }
            else {
                cout << "Ошибка при создании файла." << endl;
            }
        }
    }

    void save() {
        ofstream file(fileName);
        if (!file.is_open()) {
            cerr << "Не удалось открыть файл для сохранения!" << endl;
            return;
        }

        file << "lastGame: " << lastGame[0] << " "
            << lastGame[1] << " "
            << lastGame[2] << " "
            << lastGame[3] << endl;
        file << "levelsPasses: " << levelsPassed[0] << " "
            << levelsPassed[1] << " "
            << levelsPassed[2] << endl;
        file << "topPlayers ";

        sortRecords();
        for (const auto& pair : topPlayers) {
            file << pair.first << ":" << pair.second << " ";
        }
    }

    void sortRecords() {
        vector<pair<string, int>> c;
        for (const auto& pair : topPlayers) {
            c.push_back({ pair.first, pair.second });
        }
        topPlayers.clear();

        // Сортируем по значению (второй элемент пары)
        sort(c.begin(), c.end(), [](pair<string, int> a, pair<string, int> b) {
            return a.second < b.second; // По убыванию значений
            });

        // Выводим результат
        int i = 0;
        for (const auto& item : c) {
            topPlayers[item.first] = item.second;
            //cout << item.first << " " << item.second << endl;
        }
        //cout << endl;
    }
public:
    // Конструктор
    GuessNumber(){
        load();
    }

    int generateNum(int choice, int& m) {
        // генерация числа и массива
        int min = 1;
        int max = 0;

        switch (choice) {
        case 1:
            max = 20;
            break;
        case 2:
            max = 50;
            break;
        case 3:
            max = 100;
            break;
        default:
            return -1;
        }
        m = max;
        cout << "Сгенерировано число от 1 до " << max << endl;

        srand(static_cast<unsigned int>(time(nullptr)));
        int randomNum = min + rand() % (max - min + 1);
        //cout << "Сгенерировано число: " << randomNum << endl;
        return randomNum;
        //
    }

    void game(int choice, bool last) {
        int randomNum;
        int num, score = 0, max;
        string name;

        if (last) {
            //cout << "!" << endl;
            randomNum = lastGame[0];
            max = lastGame[1];
            score = lastGame[2];
            choice = lastGame[3];
            cout << "Сгенерировано число от 1 до " << max << endl;

        }
        else {
            lastGame = { -1,-1,-1,-1 };
            randomNum = generateNum(choice, max);
            if (randomNum == -1) {
                cout << "Некорректный выбор. Введите 1, 2 или 3." << endl;
                return;
            }
        }

        
        while(true){
            cout << "Попробуйте угадать число(-1 выход): ";
            secure_cin_int(&num);

            if (num == -1) {
                cout << "Выход...\n";
                lastGame[0] = randomNum;
                lastGame[1] = max;
                lastGame[2] = score;
                lastGame[3] = choice;
                save(); 
                return;
            }
            if (num < randomNum) {
                cout << "Загаданное число больше!\n";
                score++;
            }
            else if (num > randomNum) {
                cout << "Загаданное число меньше!\n";
                score++;
            }
            else if (num == randomNum){
                score++;
                cout << "Вы угадали!\n";

                levelsPassed[choice - 1]++;
                lastGame = { -1,-1,-1,-1 };
                
                cout << "Введите имя игрока: ";
                getline(cin, name);
                addPlayerToTop(name, score, choice);

                save();
                break;
            }
            cout << endl;
        }
    }

    bool checkLastGame() {
        if (lastGame[0] == -1) {
            return false;
        }
        return true;
    }

    // Метод для добавления игрока в топ
    //
    void addPlayerToTop(string name, int score, int choice) {
        if (choice == 1) {
            name = name + "(Лег)";
        }
        if (choice == 2) {
            name = name + "(Ср)";
        }
        if (choice == 3) {
            name = name + "(Слож)";
        }
        topPlayers[name] = score;
        vector<pair<string, int>> c;
        for (const auto& pair : topPlayers) {
            c.push_back({pair.first, pair.second});
        }
        topPlayers.clear();

        // Сортируем по значению (второй элемент пары)
        sort(c.begin(), c.end(), [](pair<string, int> a, pair<string, int> b) {
            return a.second > b.second; // По убыванию значений
            });

        // Выводим результат
        int i = 0;
        for (const auto& item : c) {
            if (i < 5) {
                topPlayers[item.first] = item.second;
                //cout << item.first << ": " << item.second << endl;
            }
            else {
                break;
            }
            i++;
        }

        //cout << endl;
    }

    void printAchievement() {
        cout << "\nВсего пройденых уровней:\n";
        cout << "Легкий: " << levelsPassed[0] << endl;
        cout << "Средних: " << levelsPassed[1] << endl;
        cout << "Сложных: " << levelsPassed[2] << endl;

        cout << "\nТоп 5 игроков" << endl;
        if (!topPlayers.empty()) {
            vector<pair<string, int>> c;
            for (const auto& pair : topPlayers) {
                c.push_back({ pair.first, pair.second });
            }
            //topPlayers.clear();

            // Сортируем по значению (второй элемент пары)
            sort(c.begin(), c.end(), [](pair<string, int> a, pair<string, int> b) {
                return a.second < b.second; // По убыванию значений
                });

            // Выводим результат
            int i = 1;
            for (const auto& item : c) {
                cout << i << ". " << item.first << ":" << item.second << endl;
                i++;
            }
            cout << endl;
        }
        else {
            cout << "Топ пока пуст" << endl;
        }

    } 

    void clear() {
        levelsPassed = { 0, 0 ,0 };
        topPlayers.clear();
        lastGame = { -1, -1, -1, -1 }; // gnrNum max score choice
        save();
    }
};
void task5() {
    GuessNumber gn;
    int choice, difficulty;

    //gn.addPlayerToTop("a", 25);
    while (true) {
        cout << "\n--- Главное меню ---" << endl;
        cout << "1. Новая игра" << endl;
        cout << "2. Продолжить старую игру" << endl;
        cout << "3. Достижения" << endl;
        cout << "4. Очистка рекордов и данных" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите пункт: ";
        secure_cin_int(&choice);

        switch (choice) {
        case 1:
            cout << "\n--- Выбор сложности ---" << endl;
            cout << "1. Легкий" << endl;
            cout << "2. Средний" << endl;
            cout << "3. Сложный" << endl;
            cout << "Выберите сложность: ";
            secure_cin_int(&difficulty);

            gn.game(difficulty, false);
            break;

        case 2:
            if (gn.checkLastGame()) {
                cout << "Продолжение старой игры..." << endl;
                gn.game(0, true);
            }
            else {
                cout << "Нет сохранённой игры для продолжения." << endl;
            }
            break;
        case 3:
            gn.printAchievement();
            break;
        case 4:
            gn.clear();
            cout << "Очищенно!\n";
            break;
        case 0:
            cout << "Выход из игры." << endl;
            return;

        default:
            cout << "Некорректный выбор." << endl;
            break;
        }
    }
}





struct WeatherData {
    string date;
    double temperature;
    double precipitation; //осадки
    double windSpeed;
    double cloudiness;
};
class WeatherDiary {
private:
    vector<WeatherData> data;
    string filename = "SaveWeatherDiary.csv"; // Название файла для сохранения

    void load() {
        // Проверяем, существует ли файл, если нет — создаём пустой
        ifstream checkFile(filename);
        if (!checkFile.is_open()) {
            ofstream createFile(filename);
            if (createFile.is_open()) {
                createFile << "Date;Temperature;Precipitation;WindSpeed;Cloudiness\n";
                createFile.close();
            }
            else {
                cerr << "Ошибка: не удалось создать файл " << filename << endl;
                return;
            }
        }
        else {
            checkFile.close();
        }

        // Теперь загружаем данные
        ifstream file(filename);
        string line;
        getline(file, line); // Пропускаем заголовок

        while (getline(file, line)) {
            stringstream ss(line);
            string date;
            double temperature, precipitation, windSpeed, cloudiness;
            char delimiter;

            getline(ss, date, ';');
            ss >> temperature >> delimiter >> precipitation >> delimiter >> windSpeed >> delimiter >> cloudiness;

            data.push_back({ date, temperature, precipitation, windSpeed, cloudiness });
        }

        file.close();
    }

    void save() {
        ofstream file(filename);

        if (!file.is_open()) {
            cerr << "Ошибка: не удалось создать или открыть файл " << filename << endl;
            return;
        }

        file << "Date;Temperature;Precipitation;WindSpeed;Cloudiness\n";
        for (const auto& record : data) {
            file << record.date << ";" << record.temperature << ";" << record.precipitation
                << ";" << record.windSpeed << ";" << record.cloudiness << "\n";
        }
        file.close();
    }

public:
    WeatherDiary() {
        load();
    }
    void addRecord(const string& date, double temp, double prec, double wind, double cloud) {
        data.push_back({ date, temp, prec, wind, cloud });
        save();
    }

    pair<pair<double, string>, pair<double, string>> findMinMaxTemp() {
        if (data.empty()) return { {0, ""}, {0, ""} };
        auto minmax = minmax_element(data.begin(), data.end(),
            [](const WeatherData& a, const WeatherData& b) {
                return a.temperature < b.temperature;
            });
        return { {minmax.first->temperature, minmax.first->date},
                {minmax.second->temperature, minmax.second->date} };
    }

    double averageTempLastWeek() {
        //cout << "!!!" << endl;
        if (data.empty()) return 0;

        time_t now = time(nullptr);
        //cout << "!!!" << endl;
        tm ltm = {};
        localtime_s(&ltm, &now);
        //cout << "!!!" << endl;
        int currentWeek = ltm.tm_yday / 7;

        double sum = 0;
        int count = 0;
        //cout << "!!!" << endl;
        for (const auto& record : data) {
            // Ручной разбор даты: "YYYY-MM-DD"
            int year, month, day;
            stringstream ss(record.date);
            char delimiter;
            ss >> year >> delimiter >> month >> delimiter >> day;

            tm record_tm = {};
            record_tm.tm_year = year - 1900;
            record_tm.tm_mon = month - 1;
            record_tm.tm_mday = day;
            mktime(&record_tm); // Вычисляем день года
            int recordWeek = record_tm.tm_yday / 7;
            if (recordWeek == currentWeek) {
                sum += record.temperature;
                ++count;
            }
        }

        return count > 0 ? sum / count : 0;
    }


    double averageTempLastMonth() {
        if (data.empty()) return 0;

        time_t now = time(nullptr);
        tm ltm = {};
        localtime_s(&ltm, &now);

        int currentMonth = ltm.tm_mon;

        double sum = 0;
        int count = 0;
        for (const auto& record : data) {
            // Ручной разбор даты: "YYYY-MM-DD"
            int year, month, day;
            stringstream ss(record.date);
            char delimiter;
            ss >> year >> delimiter >> month >> delimiter >> day;
            tm record_tm = {};
            record_tm.tm_year = year - 1900;
            record_tm.tm_mon = month - 1;
            record_tm.tm_mday = day;
            mktime(&record_tm);
            if (record_tm.tm_mon == currentMonth) {
                sum += record.temperature;
                ++count;
            }
        }

        return count > 0 ? sum / count : 0;
    }

    vector<WeatherData> findSunnyDays() {
        vector<WeatherData> sunny;
        for (const auto& record : data) {
            if (record.precipitation == 0) {
                sunny.push_back(record);
            }
        }
        sort(sunny.begin(), sunny.end(), [](const WeatherData& a, const WeatherData& b) {
            return a.cloudiness < b.cloudiness;
            });
        return sunny;
    }

    vector<WeatherData> findRainyDays() {
        vector<WeatherData> rainy;
        for (const auto& record : data) {
            if (record.precipitation > 0) {
                rainy.push_back(record);
            }
        }
        sort(rainy.begin(), rainy.end(), [](const WeatherData& a, const WeatherData& b) {
            return a.precipitation > b.precipitation;
            });
        return rainy;
    }

    string simpleForecast() {
        if (data.size() < 2) return "Недостаточно данных для прогноза";

        // Средняя температура за последние 3 дня
        double sum = 0;
        int count = min(3, (int)data.size());
        for (int i = data.size() - count; i < data.size(); ++i) {
            sum += data[i].temperature;
        }
        double avg = sum / count;

        // Определяем тенденцию
        double trend = 0;
        if (data.size() >= 2) {
            trend = data.back().temperature - data[data.size() - 2].temperature;
        }

        if (trend > 0.5) {
            return "Прогноз: температура будет расти, ожидается около " + to_string(avg + trend) + "°C";
        }
        else if (trend < -0.5) {
            return "Прогноз: температура будет падать, ожидается около " + to_string(avg + trend) + "°C";
        }
        else {
            return "Прогноз: температура останется примерно на уровне " + to_string(avg) + "°C";
        }
    }

    void exportReport() {
        string shortFilename = filename.substr(filename.length() - 3);
        string reportFilename = "ReportWeatherDiary.txt";
        ofstream file(reportFilename);

        // Проверка, удалось ли открыть файл
        if (!file.is_open()) {
            cerr << "Ошибка: не удалось создать или открыть файл " << reportFilename << endl;
            return;
        }

        pair<double, string> minData = { 0, "" };
        pair<double, string> maxData = { 0, "" };
        auto tempRange = findMinMaxTemp();
        minData = tempRange.first;
        maxData = tempRange.second;
        file << "Минимальная температура: " << minData.first << " (дата: " << minData.second << ")\n";
        file << "Максимальная температура: " << maxData.first << " (дата: " << maxData.second << ")\n";
        file << "Средняя температура (последняя неделя): " << averageTempLastWeek() << "\n";
        file << "Средняя температура (последний месяц): " << averageTempLastMonth() << "\n";
        file << "Солнечные дни (отсортировано по облачности):\n";
        for (const auto& record : findSunnyDays()) {
            file << record.date << " " << record.cloudiness << "\n";
        }
        file << "Дождливые дни (отсортировано по осадкам):\n";
        for (const auto& record : findRainyDays()) {
            file << record.date << " " << record.precipitation << "\n";
        }
        file.close();
    }


    void printLastMonthRecords() {
        time_t now = time(nullptr);
        tm current = {};
        localtime_s(&current, &now);

        int currentMonth = current.tm_mon;
        int currentYear = current.tm_year + 1900;

        cout << "Записи за последний месяц:\n";
        if (data.empty()) {
            cout << "Пусто!\n";
        }
        for (const auto& record : data) {
            stringstream ss(record.date);
            char delimiter;
            int year, month, day;
            ss >> year >> delimiter >> month >> delimiter >> day;

            if (year == currentYear && month == currentMonth + 1) {
                cout << "Дата: " << record.date
                    << ", Температура: " << record.temperature
                    << ", Осадки: " << record.precipitation
                    << ", Ветер: " << record.windSpeed
                    << ", Облачность: " << record.cloudiness << "\n";
            }
        }
    }
};
void task6() {
    WeatherDiary diary;

    while (true) {
        cout << "1 - Добавить запись\n2 - Создать отчет\n3 - Вывести записи за последний месяц\n0 - Выход\nВаш выбор: ";
        int choice;
        secure_cin_int(&choice);

        if (choice == 1) {
            string date;
            int temp, prec, wind, cloud;
            cout << "Введите дату (YYYY-MM-DD): ";
            cin >> date;

            // Проверка формата даты
            if (date.length() != 10 || date[4] != '-' || date[7] != '-') {
                cout << "Ошибка: неверный формат даты. Используйте YYYY-MM-DD.\n";
                continue;
            }

            stringstream ss(date);
            char delimiter;
            int year, month, day;
            ss >> year >> delimiter >> month >> delimiter >> day;

            if (ss.fail() || year < 1 || month < 1 || month > 12 || day < 1 || day > 31) {
                cout << "Ошибка: некорректная дата.\n";
                continue;
            }

            cout << "Введите температуру: ";
            secure_cin_int(&temp);
            if (temp < 0) {
                cout << "Ошибка: температура не может быть отрицательной.\n";
                continue;
            }

            cout << "Введите осадки: ";
            secure_cin_int(&prec);
            if (prec < 0) {
                cout << "Ошибка: количество осадков не может быть отрицательным.\n";
                continue;
            }

            cout << "Введите силу ветра: ";
            secure_cin_int(&wind);
            if (wind < 0) {
                cout << "Ошибка: сила ветра не может быть отрицательной.\n";
                continue;
            }

            cout << "Введите облачность: ";
            secure_cin_int(&cloud);
            if (cloud < 0) {
                cout << "Ошибка: облачность не может быть отрицательной.\n";
                continue;
            }

            diary.addRecord(date, temp, prec, wind, cloud);
            cout << "Запись добавлена.\n";
        }
        else if (choice == 2) {
            diary.exportReport();
            cout << "Отчет создан.\n";
        }
        else if (choice == 3) {
            diary.printLastMonthRecords();
        }
        else if (choice == 0) {
            break;
        }
        else {
            cout << "Неверный выбор.\n";
        }
    }
}







int main()
{
    setlocale(LC_ALL, "");
    int num_task = -1;
    srand(time(0));

    while (true) {
        if (num_task == -1 || num_task < 0 || 5 < num_task || !repeat_task()) {
            cout << logo_tasks;
            secure_cin_int(&num_task);
            cout << endl;
        }

        if (num_task == 1) {
            cout << "1" << endl;
            task1();
        }
        else if (num_task == 2) {
            cout << "2" << endl;
            task2();
        }
        else if (num_task == 3) {
            cout << "3" << endl;
            task3();
        }
        else if (num_task == 4) {
            cout << "4" << endl;
            task4();
        }
        else if (num_task == 5) {
            cout << "5" << endl;
            task5();
        }
        else if (num_task == 6) {
            cout << "6" << endl;
            task6();
        }
        else if (num_task == 0) {
            break;
        }
        else {
            cout << "Такой задачи нет!\n";
        }
    }
    return 0;
}