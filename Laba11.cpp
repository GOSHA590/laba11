#include <iostream>
#include <string>
#include <stdexcept>
#include <limits>
#include <cctype>
#include <algorithm>
#include <sstream>

class TrainStation {
private:
    std::string stationName;
    double ticketPrice;
    int totalSeats;
    int soldTickets;

    
    void validatePrice(double price) {
        if (price <= 0) {
            throw std::invalid_argument("Цена билета должна быть положительной");
        }
        if (price > 1000000) {
            throw std::invalid_argument("Цена билета не может превышать 1 000 000 рублей");
        }
    }

    void validateSeats(int seats) {
        if (seats <= 0) {
            throw std::invalid_argument("Количество мест должно быть положительным");
        }
    }

    void validateSoldTickets(int sold) {
        if (sold < 0 || sold > totalSeats) {
            throw std::invalid_argument("Недопустимое количество проданных билетов");
        }
    }

public:
    TrainStation() : stationName(""), ticketPrice(0.0), totalSeats(0), soldTickets(0) {}
    
    TrainStation(const std::string& name, double price, int seats)
        : stationName(name), ticketPrice(0.0), totalSeats(0), soldTickets(0) {
        setTicketPrice(price);
        setTotalSeats(seats);
    }

    void setStationName(const std::string& name) {
        if (name.empty()) {
            throw std::invalid_argument("Название станции не может быть пустым");
        }

        const std::string forbiddenChars = "!@#$%^&*()+=[]{}|;:,.<>?/\\\"'~`";
        
        for (char c : name) {
            if (forbiddenChars.find(c) != std::string::npos) {
                throw std::invalid_argument("Название станции содержит запрещенные символы. Разрешены только буквы, цифры, пробелы, дефисы и подчеркивания");
            }
        }
        
        stationName = name;
    }

    void setTicketPrice(double price) {
        validatePrice(price);
        ticketPrice = price;
    }

    void setTotalSeats(int seats) {
        validateSeats(seats);
        if (soldTickets > seats) {
            throw std::invalid_argument("Нельзя установить меньше мест, чем уже продано билетов");
        }
        totalSeats = seats;
    }

    std::string getStationName() const { return stationName; }
    double getTicketPrice() const { return ticketPrice; }
    int getTotalSeats() const { return totalSeats; }
    int getSoldTickets() const { return soldTickets; }
    int getAvailableSeats() const { return totalSeats - soldTickets; }

    bool sellTickets(int count) {
        if (count <= 0) {
            throw std::invalid_argument("Количество билетов должно быть положительным");
        }
        
        if (soldTickets + count <= totalSeats) {
            soldTickets += count;
            return true;
        }
        return false;
    }

    double calculateUnsoldRevenue() const {
        return (totalSeats - soldTickets) * ticketPrice;
    }

    double calculateTotalRevenue() const {
        return soldTickets * ticketPrice;
    }

    double getOccupancyRate() const {
        if (totalSeats == 0) return 0.0;
        return static_cast<double>(soldTickets) / totalSeats * 100.0;
    }

    void displayInfo() const {
        std::cout << "\n=== ИНФОРМАЦИЯ О ВОКЗАЛЕ ===" << std::endl;
        std::cout << "Станция: " << stationName << std::endl;
        std::cout << "Цена билета: " << ticketPrice << " руб." << std::endl;
        std::cout << "Всего мест: " << totalSeats << std::endl;
        std::cout << "Продано билетов: " << soldTickets << std::endl;
        std::cout << "Свободных мест: " << getAvailableSeats() << std::endl;
        std::cout << "Выручка от проданных билетов: " << calculateTotalRevenue() << " руб." << std::endl;
        std::cout << "Потенциальная выручка от непроданных билетов: " << calculateUnsoldRevenue() << " руб." << std::endl;
        std::cout << "Заполненность: " << getOccupancyRate() << "%" << std::endl;
        std::cout << "=============================" << std::endl;
    }
};

bool isDigitsOnly(const std::string& str) {
    for (char c : str) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

bool isDouble(const std::string& str) {
    bool dotFound = false;
    for (char c : str) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            if (c == '.' && !dotFound) {
                dotFound = true;
            } else if (c == ',' && !dotFound) {
                dotFound = true;
            } else {
                return false;
            }
        }
    }
    return true;
}

bool isValidStationName(const std::string& name) {
    if (name.empty()) return false;

    const std::string forbiddenChars = "!@#$%^&*()+=[]{}|;:,.<>?/\\\"'~`";
    
    for (char c : name) {
        if (forbiddenChars.find(c) != std::string::npos) {
            return false;
        }
    }
    return true;
}

int getIntInput(const std::string& prompt) {
    std::string input;
    int value;
    
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);

        input.erase(0, input.find_first_not_of(" \t"));
        input.erase(input.find_last_not_of(" \t") + 1);
        
        if (input.empty()) {
            std::cout << "Ошибка: Ввод не может быть пустым!" << std::endl;
            continue;
        }

        if (!isDigitsOnly(input)) {
            std::cout << "Ошибка: Введите целое положительное число без букв и символов!" << std::endl;
            continue;
        }
        
        try {
            value = std::stoi(input);
            if (value <= 0) {
                std::cout << "Ошибка: Число должно быть положительным!" << std::endl;
                continue;
            }
            break;
        } catch (const std::exception& e) {
            std::cout << "Ошибка: Недопустимое число! Попробуйте снова." << std::endl;
        }
    }
    
    return value;
}

double getDoubleInput(const std::string& prompt) {
    std::string input;
    double value;
    
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);

        input.erase(0, input.find_first_not_of(" \t"));
        input.erase(input.find_last_not_of(" \t") + 1);
        
        if (input.empty()) {
            std::cout << "Ошибка: Ввод не может быть пустым!" << std::endl;
            continue;
        }

        std::replace(input.begin(), input.end(), ',', '.');

        if (!isDouble(input)) {
            std::cout << "Ошибка: Введите число в формате 12345 без букв и лишних символов!" << std::endl;
            continue;
        }
        
        try {
            value = std::stod(input);
            if (value <= 0) {
                std::cout << "Ошибка: Число должно быть положительным!" << std::endl;
                continue;
            }
            break;
        } catch (const std::exception& e) {
            std::cout << "Ошибка: Недопустимое число! Попробуйте снова." << std::endl;
        }
    }
    
    return value;
}

std::string getStringInput(const std::string& prompt) {
    std::string input;
    
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);

        input.erase(0, input.find_first_not_of(" \t"));
        input.erase(input.find_last_not_of(" \t") + 1);
        
        if (input.empty()) {
            std::cout << "Ошибка: Ввод не может быть пустым!" << std::endl;
            continue;
        }

        if (!isValidStationName(input)) {
            std::cout << "Ошибка: Название содержит запрещенные символы! Разрешены только буквы, цифры, пробелы, дефисы и подчеркивания." << std::endl;
            continue;
        }
        
        break;
    }
    
    return input;
}

void showMenu() {
    std::cout << "\n=== МЕНЮ УПРАВЛЕНИЯ ВОКЗАЛОМ ===" << std::endl;
    std::cout << "1. Ввести данные вокзала" << std::endl;
    std::cout << "2. Продать билеты" << std::endl;
    std::cout << "3. Изменить цену билета" << std::endl;
    std::cout << "4. Изменить количество мест" << std::endl;
    std::cout << "5. Показать информацию" << std::endl;
    std::cout << "6. Выход" << std::endl;
    std::cout << "Выберите действие: ";
}

int main() {
    TrainStation station;
    int choice = 0;
    
    std::cout << "Добро пожаловать в систему управления вокзалом!" << std::endl;
    
    do {
        showMenu();
        choice = getIntInput("");
        
        try {
            switch (choice) {
                case 1: {
                    std::string name = getStringInput("Введите название станции: ");
                    double price = getDoubleInput("Введите цену билета: ");
                    int seats = getIntInput("Введите общее количество мест: ");
                    
                    station.setStationName(name);
                    station.setTicketPrice(price);
                    station.setTotalSeats(seats);
                    
                    std::cout << "Данные успешно сохранены!" << std::endl;
                    break;
                }
                
                case 2: {
                    if (station.getStationName().empty()) {
                        std::cout << "Сначала введите данные вокзала!" << std::endl;
                        break;
                    }
                    
                    int ticketsToSell = getIntInput("Сколько билетов продать? Введите число:");
                    if (station.sellTickets(ticketsToSell)) {
                        std::cout << "Успешно продано " << ticketsToSell << " билетов!" << std::endl;
                    } else {
                        std::cout << "Недостаточно свободных мест! Доступно: "
                                  << station.getAvailableSeats() << std::endl;
                    }
                    break;
                }
                
                case 3: {
                    if (station.getStationName().empty()) {
                        std::cout << "Сначала введите данные вокзала!" << std::endl;
                        break;
                    }
                    
                    double newPrice = getDoubleInput("Введите новую цену билета: ");
                    station.setTicketPrice(newPrice);
                    std::cout << "Цена билета успешно изменена!" << std::endl;
                    break;
                }
                
                case 4: {
                    if (station.getStationName().empty()) {
                        std::cout << "Сначала введите данные вокзала!" << std::endl;
                        break;
                    }
                    
                    int newSeats = getIntInput("Введите новое количество мест: ");
                    station.setTotalSeats(newSeats);
                    std::cout << "Количество мест успешно изменено!" << std::endl;
                    break;
                }
                
                case 5: {
                    if (station.getStationName().empty()) {
                        std::cout << "Сначала введите данные вокзала!" << std::endl;
                        break;
                    }
                    station.displayInfo();
                    break;
                }
                
                case 6: {
                    std::cout << "Выход из программы..." << std::endl;
                    break;
                }
                
                default: {
                    std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
                    break;
                }
            }
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << std::endl;
        }
        
    } while (choice != 6);
    
    return 0;
}
