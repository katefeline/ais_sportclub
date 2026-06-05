#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

// ==================== КЛАС FACILITY (СПОРТИВНИЙ ЗАЛ) ====================
class Facility {
private:
    int roomNumber;
    string name;
    int maxCapacity;
    string infrastructureStatus;

public:
    Facility(int num, string nm, int cap) 
        : roomNumber(num), name(nm), maxCapacity(cap), infrastructureStatus("Доступне") {}

    void SetStatus(string status) {
        infrastructureStatus = status;
    }

    int GetCapacity() const {
        return maxCapacity;
    }

    string GetName() const {
        return name;
    }

    string GetStatus() const {
        return infrastructureStatus;
    }

    int GetRoomNumber() const {
        return roomNumber;
    }

    string GetInfo() const {
        return "Зал №" + to_string(roomNumber) + ": " + name + 
               " (Місткість: " + to_string(maxCapacity) + ", Статус: " + infrastructureStatus + ")";
    }
};

// ==================== КЛАС SCHEDULEITEM (ЗАНЯТТЯ) ====================
class ScheduleItem {
private:
    int itemId;
    string type;
    string trainer;
    string status;
    Facility* gym;
    int occupiedPlaces;

public:
    ScheduleItem(int id, string t, string tr, Facility* f) 
        : itemId(id), type(t), trainer(tr), status("Доступне"), gym(f), occupiedPlaces(0) {}

    void ChangeStatus(string newStatus) {
        status = newStatus;
    }

    bool HasAvailablePlaces() const {
        return occupiedPlaces < gym->GetCapacity();
    }

    void IncrementOccupancy() {
        if (occupiedPlaces < gym->GetCapacity()) {
            occupiedPlaces++;
        }
    }

    void DecrementOccupancy() {
        if (occupiedPlaces > 0) {
            occupiedPlaces--;
        }
    }

    int GetItemId() const {
        return itemId;
    }

    string GetInfo() const {
        int availablePlaces = gym->GetCapacity() - occupiedPlaces;
        return "Заняття №" + to_string(itemId) + 
               " | Тип: " + type + 
               " | Тренер: " + trainer + 
               " | Зал: " + gym->GetName() +
               " | Вільних місць: " + to_string(availablePlaces) + "/" + to_string(gym->GetCapacity()) +
               " | Статус: " + status;
    }

    Facility* GetFacility() const {
        return gym;
    }

    string GetType() const {
        return type;
    }
};

// ==================== КЛАС CLIENT (КЛІЄНТ) ====================
class Client {
private:
    int clientId;
    string name;
    string phone;
    double balance;
    bool hasMedicalClearance;

public:
    Client(int id, string n, string p) 
        : clientId(id), name(n), phone(p), balance(0.0), hasMedicalClearance(true) {}

    void TopUpBalance(double amount) {
        balance += amount;
    }

    bool DeductBalance(double amount) {
        if (balance >= amount) {
            balance -= amount;
            return true;
        }
        return false;
    }

    int GetClientId() const {
        return clientId;
    }

    string GetName() const {
        return name;
    }

    bool HasMedicalClearance() const {
        return hasMedicalClearance;
    }

    string GetClientData() const {
        return "ID: " + to_string(clientId) + 
               " | ПІБ: " + name + 
               " | Телефон: " + phone + 
               " | Баланс: " + to_string(static_cast<int>(balance)) + " грн" +
               " | Медичний допуск: " + (hasMedicalClearance ? "Так" : "Ні");
    }
};

// ==================== КЛАС BOOKING (БРОНЮВАННЯ) ====================
class Booking {
private:
    int bookingId;
    ScheduleItem* item;
    int clientId;
    string bookingStatus;

public:
    Booking(int id, ScheduleItem* sItem, int cId) 
        : bookingId(id), item(sItem), clientId(cId), bookingStatus("Активний") {
        item->IncrementOccupancy();
    }

    void CancelBooking() {
        if (bookingStatus == "Активний") {
            bookingStatus = "Скасовано";
            item->DecrementOccupancy();
        }
    }

    void ConfirmAttendance() {
        if (bookingStatus == "Активний") {
            bookingStatus = "Відвідано";
        }
    }

    int GetBookingId() const {
        return bookingId;
    }

    int GetClientId() const {
        return clientId;
    }

    int GetItemId() const {
        return item->GetItemId();
    }

    string GetStatus() const {
        return bookingStatus;
    }

    string GetInfo() const {
        return "Бронювання №" + to_string(bookingId) + 
               " | Клієнт ID: " + to_string(clientId) + 
               " | Заняття №" + to_string(item->GetItemId()) + 
               " | Статус: " + bookingStatus;
    }
};

// ==================== КЛАС SCHEDULEMANAGER (МЕНЕДЖЕР РОЗКЛАДУ) ====================
class ScheduleManager {
private:
    vector<ScheduleItem> items;
    vector<Client> clients;
    vector<Booking> bookings;
    vector<Facility> facilities;
    int nextBookingId;

public:
    ScheduleManager() : nextBookingId(1) {}

    void AddFacility(Facility f) {
        facilities.push_back(f);
    }

    void AddScheduleItem(ScheduleItem item) {
        items.push_back(item);
    }

    void AddClient(Client client) {
        clients.push_back(client);
    }

    bool CreateBooking(int clientId, int itemId) {
        // Знайти клієнта
        Client* client = nullptr;
        for (auto& c : clients) {
            if (c.GetClientId() == clientId) {
                client = &c;
                break;
            }
        }

        if (!client) {
            cout << "Помилка: Клієнт з ID " << clientId << " не знайдений!\n";
            return false;
        }

        // Перевірити медичний допуск
        if (!client->HasMedicalClearance()) {
            cout << "Помилка: У клієнта відсутній медичний допуск!\n";
            return false;
        }

        // Знайти заняття
        ScheduleItem* scheduleItem = nullptr;
        for (auto& item : items) {
            if (item.GetItemId() == itemId) {
                scheduleItem = &item;
                break;
            }
        }

        if (!scheduleItem) {
            cout << "Помилка: Заняття з ID " << itemId << " не знайдене!\n";
            return false;
        }

        // Перевірити доступність місць
        if (!scheduleItem->HasAvailablePlaces()) {
            cout << "Помилка: На занятті немає вільних місць!\n";
            return false;
        }

        // Створити бронювання
        Booking newBooking(nextBookingId++, scheduleItem, clientId);
        bookings.push_back(newBooking);

        cout << "✓ Бронювання успішно створено! (ID: " << newBooking.GetBookingId() << ")\n";
        return true;
    }

    bool CancelBooking(int bookingId) {
        for (auto& booking : bookings) {
            if (booking.GetBookingId() == bookingId) {
                booking.CancelBooking();
                cout << "✓ Бронювання №" << bookingId << " успішно скасовано!\n";
                return true;
            }
        }
        cout << "Помилка: Бронювання з ID " << bookingId << " не знайдено!\n";
        return false;
    }

    bool ConfirmAttendance(int bookingId) {
        for (auto& booking : bookings) {
            if (booking.GetBookingId() == bookingId) {
                booking.ConfirmAttendance();
                cout << "✓ Присутність підтверджено для бронювання №" << bookingId << "!\n";
                return true;
            }
        }
        cout << "Помилка: Бронювання з ID " << bookingId << " не знайдено!\n";
        return false;
    }

    void ShowGlobalSchedule() const {
        cout << "\n========== ГЛОБАЛЬНИЙ РОЗКЛАД ЗАНЯТЬ ==========\n";
        if (items.empty()) {
            cout << "Розклад порожній.\n";
        } else {
            for (const auto& item : items) {
                cout << item.GetInfo() << "\n";
            }
        }
        cout << "===============================================\n";
    }

    void ShowAllClients() const {
        cout << "\n========== СПИСОК КЛІЄНТІВ ==========\n";
        if (clients.empty()) {
            cout << "Клієнтів немає.\n";
        } else {
            for (const auto& client : clients) {
                cout << client.GetClientData() << "\n";
            }
        }
        cout << "====================================\n";
    }

    void ShowAllBookings() const {
        cout << "\n========== СПИСОК БРОНЮВАНЬ ==========\n";
        if (bookings.empty()) {
            cout << "Бронювань немає.\n";
        } else {
            for (const auto& booking : bookings) {
                cout << booking.GetInfo() << "\n";
            }
        }
        cout << "=====================================\n";
    }

    void ShowFacilities() const {
        cout << "\n========== ІНФРАСТРУКТУРА (ЗАЛИ) ==========\n";
        if (facilities.empty()) {
            cout << "Залів немає.\n";
        } else {
            for (const auto& facility : facilities) {
                cout << facility.GetInfo() << "\n";
            }
        }
        cout << "==========================================\n";
    }

    Facility* GetFacilityByNumber(int num) {
        for (auto& f : facilities) {
            if (f.GetRoomNumber() == num) {
                return &f;
            }
        }
        return nullptr;
    }

    bool ClientExists(int clientId) const {
        for (const auto& c : clients) {
            if (c.GetClientId() == clientId) {
                return true;
            }
        }
        return false;
    }

    bool ScheduleItemExists(int itemId) const {
        for (const auto& item : items) {
            if (item.GetItemId() == itemId) {
                return true;
            }
        }
        return false;
    }
};

// ==================== КЛАС ADMINISTRATOR (АДМІНІСТРАТОР) ====================
class Administrator {
private:
    ScheduleManager* manager;
    string currentSessionUser;
    string userRole;
    bool isAuthenticated;

    void HandleError() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Помилка вводу! Спробуйте ще раз.\n";
    }

    bool ValidateCredentials(string username, string password) {
        // Захардкоджені облікові записи для демонстрації
        if (username == "admin" && password == "admin123") {
            currentSessionUser = "Адміністратор";
            userRole = "Адміністратор";
            return true;
        } else if (username == "trainer" && password == "trainer123") {
            currentSessionUser = "Тренер";
            userRole = "Тренер";
            return true;
        }
        return false;
    }

public:
    Administrator(ScheduleManager* mgr) 
        : manager(mgr), currentSessionUser(""), userRole(""), isAuthenticated(false) {}

    bool Login() {
        string username, password;
        int attempts = 0;
        const int maxAttempts = 3;

        cout << "\n";
        cout << "╔════════════════════════════════════════════╗\n";
        cout << "║         АВТОРИЗАЦІЯ В СИСТЕМІ             ║\n";
        cout << "╚════════════════════════════════════════════╝\n";
        cout << "\nДля демонстрації використовуйте:\n";
        cout << "  Адміністратор: admin / admin123\n";
        cout << "  Тренер: trainer / trainer123\n\n";

        while (attempts < maxAttempts) {
            cout << "Логін: ";
            cin >> username;
            cout << "Пароль: ";
            cin >> password;

            if (ValidateCredentials(username, password)) {
                isAuthenticated = true;
                cout << "\n✓ Авторизація успішна!\n";
                cout << "✓ Вітаємо, " << currentSessionUser << "!\n";
                return true;
            } else {
                attempts++;
                if (attempts < maxAttempts) {
                    cout << "\n✗ Невірний логін або пароль! ";
                    cout << "Спроб залишилось: " << (maxAttempts - attempts) << "\n\n";
                }
            }
        }

        cout << "\n✗ Перевищено кількість спроб входу.\n";
        cout << "Доступ заборонено.\n";
        return false;
    }

    void DisplayMainMenu() {
        cout << "\n";
        cout << "╔════════════════════════════════════════════╗\n";
        cout << "║   АІС СПОРТКЛУБУ - ГОЛОВНЕ МЕНЮ           ║\n";
        cout << "║   Користувач: " << left << setw(28) << currentSessionUser << "║\n";
        cout << "╠════════════════════════════════════════════╣\n";
        cout << "║  1. Перегляд розкладу занять              ║\n";
        
        if (userRole == "Адміністратор") {
            cout << "║  2. Запис клієнта на заняття              ║\n";
        }
        
        cout << "║  3. Підтвердження присутності             ║\n";
        
        if (userRole == "Адміністратор") {
            cout << "║  4. Скасування запису                     ║\n";
        }
        
        cout << "║  5. Моніторинг інфраструктури             ║\n";
        cout << "║  6. Перегляд списку клієнтів              ║\n";
        cout << "║  7. Перегляд всіх бронювань               ║\n";
        
        if (userRole == "Адміністратор") {
            cout << "║  8. Реєстрація нового клієнта             ║\n";
        }
        
        cout << "║  0. Вихід з програми                      ║\n";
        cout << "╚════════════════════════════════════════════╝\n";
        cout << "Оберіть опцію: ";
    }

    void ProcessUserInput() {
        int choice;
        
        while (true) {
            DisplayMainMenu();
            
            if (!(cin >> choice)) {
                HandleError();
                continue;
            }

            switch (choice) {
                case 1:
                    manager->ShowGlobalSchedule();
                    break;
                
                case 2: {
                    if (userRole != "Адміністратор") {
                        cout << "\n✗ Доступ заборонено! Тільки адміністратори можуть створювати бронювання.\n";
                        break;
                    }
                    int clientId, itemId;
                    cout << "\n--- Запис клієнта на заняття ---\n";
                    cout << "Введіть ID клієнта: ";
                    if (!(cin >> clientId)) {
                        HandleError();
                        break;
                    }
                    if (!manager->ClientExists(clientId)) {
                        cout << "Клієнт з таким ID не існує!\n";
                        break;
                    }
                    cout << "Введіть ID заняття: ";
                    if (!(cin >> itemId)) {
                        HandleError();
                        break;
                    }
                    if (!manager->ScheduleItemExists(itemId)) {
                        cout << "Заняття з таким ID не існує!\n";
                        break;
                    }
                    manager->CreateBooking(clientId, itemId);
                    break;
                }
                
                case 3: {
                    int bookingId;
                    cout << "\n--- Підтвердження присутності ---\n";
                    cout << "Введіть ID бронювання: ";
                    if (!(cin >> bookingId)) {
                        HandleError();
                        break;
                    }
                    manager->ConfirmAttendance(bookingId);
                    break;
                }
                
                case 4: {
                    if (userRole != "Адміністратор") {
                        cout << "\n✗ Доступ заборонено! Тільки адміністратори можуть скасовувати бронювання.\n";
                        break;
                    }
                    int bookingId;
                    cout << "\n--- Скасування бронювання ---\n";
                    cout << "Введіть ID бронювання: ";
                    if (!(cin >> bookingId)) {
                        HandleError();
                        break;
                    }
                    manager->CancelBooking(bookingId);
                    break;
                }
                
                case 5:
                    manager->ShowFacilities();
                    break;
                
                case 6:
                    manager->ShowAllClients();
                    break;
                
                case 7:
                    manager->ShowAllBookings();
                    break;
                
                case 8: {
                    if (userRole != "Адміністратор") {
                        cout << "\n✗ Доступ заборонено! Тільки адміністратори можуть реєструвати нових клієнтів.\n";
                        break;
                    }
                    int clientId;
                    string name, phone;
                    cout << "\n--- Реєстрація нового клієнта ---\n";
                    cout << "Введіть ID клієнта: ";
                    if (!(cin >> clientId)) {
                        HandleError();
                        break;
                    }
                    cin.ignore();
                    cout << "Введіть ПІБ: ";
                    getline(cin, name);
                    cout << "Введіть телефон: ";
                    getline(cin, phone);
                    
                    Client newClient(clientId, name, phone);
                    manager->AddClient(newClient);
                    cout << "✓ Клієнт успішно зареєстрований!\n";
                    break;
                }
                
                case 0:
                    cout << "\nДякуємо за використання АІС Спортклубу!\n";
                    cout << "Програма завершена.\n";
                    return;
                
                default:
                    cout << "Невірний вибір! Спробуйте ще раз.\n";
            }
        }
    }
};

// ==================== ФУНКЦІЯ ІНІЦІАЛІЗАЦІЇ ТЕСТОВИХ ДАНИХ ====================
void InitializeTestData(ScheduleManager& manager) {
    // Створення залів (інфраструктури)
    Facility gym1(1, "Зал А (Йога)", 15);
    Facility gym2(2, "Зал B (Кросфіт)", 10);
    Facility gym3(3, "Ринг (Бокс)", 2);
    Facility gym4(4, "Басейн (Аквааеробіка)", 20);

    manager.AddFacility(gym1);
    manager.AddFacility(gym2);
    manager.AddFacility(gym3);
    manager.AddFacility(gym4);

    // Створення занять (згідно з Додатком В)
    ScheduleItem item1(101, "Йога (Групове)", "Коваленко О. М.", manager.GetFacilityByNumber(1));
    ScheduleItem item2(102, "Кросфіт (Інтенсив)", "Петренко В. І.", manager.GetFacilityByNumber(2));
    ScheduleItem item3(201, "Бокс (Індивідуальне)", "Сидоренко Д. О.", manager.GetFacilityByNumber(3));
    ScheduleItem item4(301, "Аквааеробіка", "Ткаченко Г. В.", manager.GetFacilityByNumber(4));

    manager.AddScheduleItem(item1);
    manager.AddScheduleItem(item2);
    manager.AddScheduleItem(item3);
    manager.AddScheduleItem(item4);

    // Створення тестових клієнтів
    Client client1(1, "Іванова Марія Петрівна", "+380501234567");
    Client client2(2, "Петров Олег Васильович", "+380671234567");
    Client client3(3, "Сидоренко Ганна Іванівна", "+380931234567");

    client1.TopUpBalance(500.0);
    client2.TopUpBalance(300.0);
    client3.TopUpBalance(450.0);

    manager.AddClient(client1);
    manager.AddClient(client2);
    manager.AddClient(client3);
}

// ==================== ГОЛОВНА ФУНКЦІЯ ====================
int main() {
    // Налаштування кодування для коректного відображення українських символів
    setlocale(LC_ALL, "uk_UA.UTF-8");

    cout << "\n";
    cout << "╔════════════════════════════════════════════════════════╗\n";
    cout << "║         АВТОМАТИЗОВАНА ІНФОРМАЦІЙНА СИСТЕМА           ║\n";
    cout << "║              УПРАВЛІННЯ СПОРТКЛУБОМ                   ║\n";
    cout << "║                                                        ║\n";
    cout << "║         Курсова робота з дисципліни                   ║\n";
    cout << "║              «Програмування 2»                        ║\n";
    cout << "║                                                        ║\n";
    cout << "║         Виконала: Шадріна К.О.                        ║\n";
    cout << "║         Група: ІП-ЗП51                                ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n";

    // Ініціалізація системи
    ScheduleManager scheduleManager;
    InitializeTestData(scheduleManager);

    cout << "\n✓ Система ініціалізована успішно!\n";
    cout << "✓ Завантажено тестові дані (зали, розклад, клієнти).\n";

    // Авторизація користувача
    Administrator admin(&scheduleManager);
    
    if (!admin.Login()) {
        // Якщо авторизація не вдалася - завершити програму
        cout << "\nПрограму завершено.\n";
        return 1;
    }

    // Запуск інтерфейсу адміністратора після успішної авторизації
    admin.ProcessUserInput();

    return 0;
}
