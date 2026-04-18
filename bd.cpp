#include <iostream>
#include <pqxx/pqxx>
#include <string>

int main() {
    // Configuración de conexión
    std::string cadena_conexion = "host=localhost port=5432 dbname=postgres user=postgres password=admin";

    try {
        pqxx::connection c{ pqxx::zview(cadena_conexion) };

        if (c.is_open()) {
            std::cout << "Conectado a la base de datos." << std::endl;

            // 1. Empezamos una transacción
            pqxx::work txn(c);

            // 2. Aseguramos que la tabla existe
            txn.exec("CREATE TABLE IF NOT EXISTS programadores (id SERIAL PRIMARY KEY, nombre TEXT, nivel TEXT);");

            std::cout << "Insertando 20 registros..." << std::endl;

            // 3. Bucle para crear 20 registros
            for (int i = 1; i <= 20; ++i) {
                // Creamos un nombre dinámico: "Programador 1", "Programador 2", etc.
                std::string nombre = "Programador " + std::to_string(i);
                std::string nivel = (i % 2 == 0) ? "Senior" : "Junior"; // Alterna niveles

                // Ejecutamos la inserción
                // Usamos txn.quote() para que sea seguro contra caracteres extraños
                txn.exec("INSERT INTO programadores (nombre, nivel) VALUES (" +
                    txn.quote(nombre) + ", " +
                    txn.quote(nivel) + ");");
            }

            // 4. GUARDAR CAMBIOS (Importante: si no haces commit, no se guarda nada)
            txn.commit();

            std::cout << "¡Listo! Se han creado 20 registros exitosamente." << std::endl;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "ERROR: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}