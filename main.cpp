#include <iostream>
#include <string>
#include <libpq-fe.h>

class ClientManager {
private:
    PGconn* conn;

    void executeSQL(const std::string& sql) {
        PGresult* res = PQexec(conn, sql.c_str());
        if (PQresultStatus(res) != PGRES_COMMAND_OK) {
            std::cerr << "SQL error: " << PQerrorMessage(conn) << std::endl;
        }
        PQclear(res);
    }

public:
    explicit ClientManager(const std::string& conninfo) {
        conn = PQconnectdb(conninfo.c_str());
        if (PQstatus(conn) != CONNECTION_OK) {
            std::cerr << "Connection failed: " << PQerrorMessage(conn) << std::endl;
            PQfinish(conn);
            conn = nullptr;
        }
    }

    ~ClientManager() {
        if (conn) PQfinish(conn);
    }

    void createTables() {
        executeSQL("CREATE TABLE IF NOT EXISTS Clients ("
                   "id SERIAL PRIMARY KEY, "
                   "first_name VARCHAR(50), "
                   "last_name VARCHAR(50), "
                   "email VARCHAR(100) UNIQUE);");

        executeSQL("CREATE TABLE IF NOT EXISTS Phones ("
                   "id SERIAL PRIMARY KEY, "
                   "client_id INT REFERENCES Clients(id) ON DELETE CASCADE, "
                   "phone VARCHAR(20));");
    }

    void addClient(const std::string& firstName, const std::string& lastName, const std::string& email) {
        executeSQL("INSERT INTO Clients (first_name, last_name, email) VALUES ('" +
                   firstName + "', '" + lastName + "', '" + email + "');");
    }

    void addPhone(int clientId, const std::string& phone) {
        executeSQL("INSERT INTO Phones (client_id, phone) VALUES (" +
                   std::to_string(clientId) + ", '" + phone + "');");
    }

    void updateClient(int clientId, const std::string& firstName, const std::string& lastName, const std::string& email) {
        executeSQL("UPDATE Clients SET first_name='" + firstName +
                   "', last_name='" + lastName +
                   "', email='" + email +
                   "' WHERE id=" + std::to_string(clientId) + ";");
    }

    void deletePhone(int phoneId) {
        executeSQL("DELETE FROM Phones WHERE id=" + std::to_string(phoneId) + ";");
    }

    void deleteClient(int clientId) {
        executeSQL("DELETE FROM Clients WHERE id=" + std::to_string(clientId) + ";");
    }

    void findClient(const std::string& keyword) {
        std::string sql =
            "SELECT Clients.id, first_name, last_name, email, phone "
            "FROM Clients LEFT JOIN Phones ON Clients.id = Phones.client_id "
            "WHERE first_name ILIKE '%" + keyword +
            "%' OR last_name ILIKE '%" + keyword +
            "%' OR email ILIKE '%" + keyword +
            "%' OR phone ILIKE '%" + keyword + "%';";

        PGresult* res = PQexec(conn, sql.c_str());
        if (PQresultStatus(res) == PGRES_TUPLES_OK) {
            int rows = PQntuples(res);
            for (int i = 0; i < rows; i++) {
                std::cout << "ID: " << PQgetvalue(res, i, 0)
                          << ", Name: " << PQgetvalue(res, i, 1) << " " << PQgetvalue(res, i, 2)
                          << ", Email: " << PQgetvalue(res, i, 3)
                          << ", Phone: " << (PQgetvalue(res, i, 4)[0] ? PQgetvalue(res, i, 4) : "N/A")
                          << std::endl;
            }
        } else {
            std::cerr << "Search error: " << PQerrorMessage(conn) << std::endl;
        }
        PQclear(res);
    }
};

int main() {
    // Подключение к PostgreSQL (замените параметры на свои!)
    ClientManager manager("host=localhost port=5432 dbname=testdb user=postgres password=yourpassword");

    manager.createTables();

    manager.addClient("Иван", "Иванов", "ivan@example.com");
    manager.addClient("Петр", "Петров", "petr@example.com");

    manager.addPhone(1, "+79991234567");
    manager.addPhone(1, "+79997654321");
    manager.addPhone(2, "+79995554433");

    manager.updateClient(2, "Петр", "Сидоров", "petr_new@example.com");

    std::cout << "\nПоиск по ключевому слову 'Иван':\n";
    manager.findClient("Иван");

    std::cout << "\nПоиск по телефону '+79995554433':\n";
    manager.findClient("+79995554433");

    manager.deletePhone(2);
    manager.deleteClient(1);

    std::cout << "\nПосле удаления:\n";
    manager.findClient("Иван");

    return 0;
}
