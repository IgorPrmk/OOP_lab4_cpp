#include "File.h"

bool File::save_available(const std::string& file_path, const std::vector<std::unique_ptr<Attraction>>& attractions) {

    //відкриття файлу для запису
    std::ofstream file(file_path);

    //якщо файл не було відкрито
    if (!file) {
        if (g_current_log_language == LogLanguage::Ukrainian) {
            throw FileOpenException("save_available: не вдалося відкрити файл '" + file_path + "' для запису");
        }
        else {
            throw FileOpenException("save_available: cannot open file '" + file_path + "' for writing");
        }
    }

    //построкове записування атракціонів у файл
    for (const auto& currentAttraction : attractions) {
        //правильний запис атракціону у файл відповідно до типу
        file << currentAttraction->write_attraction_type() << std::endl;
    }

    return true;
}

bool File::load_available_attraction(const std::string& file_path, std::vector<std::unique_ptr<Attraction>>& downloaded_attractions) {
    //відкриття файлу для читання
    std::ifstream file(file_path);

    //якщо файл не було знайдено
    //програма створить новий список, тому без виключення
    if (!file) {
        return false;
    }

    //очищення вектора перед завантаженням
    downloaded_attractions.clear();

    //рядок із файлу
    std::string line;

    //построкове читання файлу
    while (std::getline(file, line)) {

        //якщо рядок порожній
        if (line.empty()) {
            //то пропускаємо його
            continue;
        }

        //створення атракціону відповідного типу
        auto current_attraction = _read_attraction_type_(line);

        //якщо атракціон було успішно створено
        if (current_attraction) {
            //то додаємо його до вектора завантажених атракціонів
            downloaded_attractions.push_back(std::move(current_attraction));
        }
    }

    //якщо файл було знайдено
    return true;
}

bool File::save_selected(const std::string& user_name, const std::vector<std::unique_ptr<Attraction>>& selected) {
    //створення папки selections
    std::filesystem::create_directories("selections");

    //коректний шлях до файлу користувача
    std::string path = "selections/" + correct_file_name(user_name) + ".txt";

    //відкриття файлу для запису (додавання в кінець файлу)
    std::ofstream file(path, std::ios::app);

    //якщо файл не було відкрито
    if (!file) {
        if (g_current_log_language == LogLanguage::Ukrainian) {
            throw FileOpenException("save_selected: не вдалося відкрити файл '" + path + "' для запису");
        }
        else {
            throw FileOpenException("save_selected: cannot open file '" + path + "' for writing");
        }
    }

    //запис і'мя користувача
    file << user_name << std::endl;

    //запис вибраних атракціонів
    for (const auto& current_selected : selected) {
        //правильний запис атракціону у файл відповідно до типу
        file << current_selected->write_attraction_type() << std::endl;
    }

    //загальна вартість вибраних атракціонів
    double total = 0.0;

    //підрахунок загальної вартості
    for (const auto& current_selected : selected) {
        total += current_selected->get_price();
    }

    //запис загальної вартості у файл
    file << "Total: $" << total << std::endl;

    return true;
}

void File::print_all_selections() {
    //створення папки selections
    std::filesystem::create_directories("selections");

    //прохід по всіх файлах у папці selections
    for (const auto& current_file_inside : std::filesystem::directory_iterator("selections")) {

        //якщо це не звичайний файл
        if (!current_file_inside.is_regular_file()) {
            //то пропускаємо
            continue;
        }

        std::cout << std::endl;
        //і'мя файлу
        std::cout << current_file_inside.path().filename().string() << std::endl;
        //відкриття файлу для читання
        std::ifstream file(current_file_inside.path());
        //рядок файлу
        std::string line;
        //виведення рядків файлу
        while (std::getline(file, line)) {
            std::cout << line << std::endl;
        }
    }
}

bool File::clear_available(const std::string& path) {

    //відкриття файлу для запису з видаленням вмісту
    std::ofstream file(path, std::ios::trunc);

    //якщо файл не було відкрито
    if (!file) {
        if (g_current_log_language == LogLanguage::Ukrainian) {
            throw FileOpenException("clear_available: не вдалося відкрити файл '" + path + "' для очищення");
        }
        else {
            throw FileOpenException("clear_available: cannot open file '" + path + "' for truncating");
        }
    }

    //успішне очищення
    return true;
}

std::string File::correct_file_name(std::string name) {

    //якщо ім'я порожнє
    if (name.empty()) {
        return "user";
    }

    //заміна заборонених символів на '_'
    for (char& c : name) {
        if (c == '/' ||
            c == '\\' ||
            c == ':' ||
            c == '*' ||
            c == '?' ||
            c == '"' ||
            c == '<' ||
            c == '>' ||
            c == '|'
            ) {
            c = '_';
        }
    }

    return name;
}

std::unique_ptr<Attraction> File::_read_attraction_type_(const std::string& line) {
    //========================== як виглядають сегменти рядка
    //Indoor   |   Name    |   Price   |
    //Outdoor  |   Name    |   Price   |   min_temperature  |   max_temperature  |
    //=======================================================

    //поділений рядок на сегменти по роздільнику '|'
    std::vector<std::string> divided_line;

    std::string temp;

    //вхідний потік (як cin) (для getline)
    std::istringstream input_stream(line);

    //розділення рядка по '|'
    while (std::getline(input_stream, temp, '|')) {
        divided_line.push_back(temp);
    }

    //якщо рядок порожній
    if (divided_line.empty()) {
        return nullptr;
    }

    //отримання типу атракціону (перший сегмент рядка: Indoor/Outdoor)
    const std::string& attraction_type = divided_line[0];

    //спроба створення атракціону відповідного типу
    try {
        //якщо тип атракціону Indoor
        if (attraction_type == "Indoor") {

            //перевірка наявності необхідної кількості сегментів
            //Тип, Назва, Ціна - 3 сегменти
            if (divided_line.size() < 3) {
                return nullptr;
            }

            //отримання назви та ціни атракціону
            std::string name = divided_line[1];
            double price = std::stod(divided_line[2]);

            //вказівник на атракціон Indoor
            return std::make_unique<IndoorAttraction>(name, price);
        }
        //якщо тип атракціону Outdoor
        else if (attraction_type == "Outdoor") {

            //перевірка наявності необхідної кількості сегментів
            //Тип, Назва, Ціна, Мін темп., Макс темп. - 5 сегментів
            if (divided_line.size() < 5) {
                return nullptr;
            }

            //отримання назви, ціни, мінімальної та максимальної температур
            std::string name = divided_line[1];
            double price = std::stod(divided_line[2]);
            double min_temperature = std::stod(divided_line[3]);
            double max_temperature = std::stod(divided_line[4]);

            //вказівник на атракціон Outdoor
            return std::make_unique<OutdoorAttraction>(name, price, min_temperature, max_temperature);
        }
        //якщо невідомий тип атракціону 
        else {
            return nullptr;
        }
    }
    //якщо stod викинув виключення про неправильний формат числа
    catch (...) {
        return nullptr;
    }
}