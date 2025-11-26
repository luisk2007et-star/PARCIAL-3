#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm> 
using namespace std;



struct Usuario {
    int id;
    string nombre;
    string correo;
    string contrasena;
    string direccion;
    string metodoPago;
};

struct Producto {
    int id;
    string nombre;
    string descripcion;
    double precio;
    int stock;
};

struct Comentario {
    int idUsuario;
    string comentario;
    string fecha; 
};

struct ItemCarrito {
    Producto producto;
    int cantidad;
};



int convertirEntero(const string &texto) {
    int valor = 0;
    stringstream ss(texto);
    ss >> valor;
    return valor;
}

double convertirDouble(const string &texto) {
    double valor = 0;
    stringstream ss(texto);
    ss >> valor;
    return valor;
}



vector<Usuario> cargarUsuarios(const string &nombreArchivo) {
    vector<Usuario> usuarios;
    ifstream archivo(nombreArchivo.c_str());
    string linea;
    getline(archivo, linea);

    while (getline(archivo, linea)) {
        stringstream ss(linea);
        Usuario u;
        string idStr;
        getline(ss, idStr, ',');
        getline(ss, u.nombre, ',');
        getline(ss, u.correo, ',');
        getline(ss, u.contrasena, ',');
        getline(ss, u.direccion, ',');
        getline(ss, u.metodoPago, ',');
        u.id = convertirEntero(idStr);
        usuarios.push_back(u);
    }
    return usuarios;
}

vector<Producto> cargarProductos(const string &nombreArchivo) {
    vector<Producto> productos;
    ifstream archivo(nombreArchivo.c_str());
    string linea;
    getline(archivo, linea);

    while (getline(archivo, linea)) {
        stringstream ss(linea);
        Producto p;
        string idStr, precioStr, stockStr;
        getline(ss, idStr, ',');
        getline(ss, p.nombre, ',');
        getline(ss, p.descripcion, ',');
        getline(ss, precioStr, ',');
        getline(ss, stockStr, ',');
        p.id = convertirEntero(idStr);
        p.precio = convertirDouble(precioStr);
        p.stock = convertirEntero(stockStr);
        productos.push_back(p);
    }
    return productos;
}

vector<Comentario> cargarComentarios(const string &nombreArchivo) {
    vector<Comentario> comentarios;
    ifstream archivo(nombreArchivo.c_str());
    string linea;
    getline(archivo, linea);

    while (getline(archivo, linea)) {
        stringstream ss(linea);
        Comentario c;
        string idStr;
        getline(ss, idStr, ',');
        getline(ss, c.comentario, ',');
        getline(ss, c.fecha, ',');
        c.idUsuario = convertirEntero(idStr);
        comentarios.push_back(c);
    }
    return comentarios;
}



Usuario *iniciarSesion(vector<Usuario> &usuarios, const string &correo, const string &contrasena) {
    for (size_t i = 0; i < usuarios.size(); ++i)
        if (usuarios[i].correo == correo && usuarios[i].contrasena == contrasena)
            return &usuarios[i];
    return NULL;
}

vector<Producto> listarProductosBajoStock(const vector<Producto> &productos) {
    vector<Producto> bajos;
    for (const auto &p : productos)
        if (p.stock < 15)
            bajos.push_back(p);
    return bajos;
}

void mostrarCarrito(const vector<ItemCarrito> &carrito) {
    cout << "\n=== CARRITO DE COMPRAS ===\n";
    double total = 0;
    for (const auto &i : carrito) {
        double subtotal = i.cantidad * i.producto.precio;
        cout << i.producto.nombre << " (Precio: $" << i.producto.precio
             << ", Cantidad: " << i.cantidad
             << ") = $" << subtotal << "\n";
        total += subtotal;
    }
    cout << "TOTAL: $" << total << "\n";
}

void guardarCarritoArchivo(const Usuario &usuario, const vector<ItemCarrito> &carrito) {
    ofstream archivo("Carrito.txt", ios::app);

    for (const auto &i : carrito) {
        double subtotal = i.cantidad * i.producto.precio;
        archivo << usuario.id << ","
                << usuario.nombre << ","
                << i.producto.id << ","
                << i.producto.nombre << ","
                << i.cantidad << ","
                << i.producto.precio << ","
                << subtotal << "\n";
    }

    archivo.close();
}

void mostrarCarritoArchivo() {
    ifstream archivo("Carrito.txt");
    if (!archivo) {
        cout << "No hay carrito registrado.\n";
        return;
    }

    string linea;
    cout << "\n=== CONTENIDO DEL CARRITO GUARDADO ===\n";
    cout << "Usuario | Producto | Cantidad | Precio | Subtotal\n";
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string idUsuario, nombreUsuario, idProd, nombreProd, cantidad, precio, subtotal;

        getline(ss, idUsuario, ',');
        getline(ss, nombreUsuario, ',');
        getline(ss, idProd, ',');
        getline(ss, nombreProd, ',');
        getline(ss, cantidad, ',');
        getline(ss, precio, ',');
        getline(ss, subtotal, ',');

        cout << nombreUsuario << " | " << nombreProd << " | " << cantidad
             << " | $" << precio << " | $" << subtotal << "\n";
    }
}




void reporteTop5Stock(const vector<Producto> &productos) {

    vector<Producto> orden = productos;

    sort(orden.begin(), orden.end(),
         [](const Producto &a, const Producto &b) {
             return a.stock < b.stock;
         });

    cout << "\n=== 5 PRODUCTOS CON MENOR STOCK ===\n";
    cout << "ID | Nombre | Stock\n";

    for (size_t i = 0; i < orden.size() && i < 5; i++) {
        cout << orden[i].id << " | "
             << orden[i].nombre << " | "
             << orden[i].stock << "\n";
    }
}


void reporteComentariosPorFecha(const vector<Comentario> &comentarios) {
    string fecha;
    cout << "Ingrese la fecha (YYYY-MM-DD): ";
    cin >> fecha;

    int contador = 0;
    for (const auto &c : comentarios)
        if (c.fecha == fecha)
            contador++;

    cout << "\n=== COMENTARIOS EN " << fecha << " ===\n";
    cout << "Fecha | Cantidad\n";
    cout << fecha << " | " << contador << "\n";
}


void reporteMaxMinPrecio(const vector<Producto> &productos) {
    if (productos.empty()) {
        cout << "No hay productos cargados.\n";
        return;
    }

    double minP = productos[0].precio;
    double maxP = productos[0].precio;

    for (const auto &p : productos) {
        if (p.precio < minP) minP = p.precio;
        if (p.precio > maxP) maxP = p.precio;
    }

    cout << "\n=== PRECIO MÍNIMO Y MÁXIMO ===\n";
    cout << "Mínimo: $" << minP << "\n";
    cout << "Máximo: $" << maxP << "\n";
}



int main() {
    vector<Usuario> usuarios = cargarUsuarios("Usuarios.txt");
    vector<Producto> productos = cargarProductos("Productos.txt");
    vector<Comentario> comentarios = cargarComentarios("Comentarios.txt");
    vector<ItemCarrito> carrito;

    string correo, contrasena;
    cout << "Correo electrónico: ";
    getline(cin, correo);
    cout << "Contraseña: ";
    getline(cin, contrasena);

    Usuario *usuarioActual = iniciarSesion(usuarios, correo, contrasena);
    if (!usuarioActual) {
        cout << "Usuario o contraseña inválidos.\n";
        return 0;
    }

    int opcion;
    do {
        cout << "\n=== MENÚ PRINCIPAL ===\n";
        cout << "1. Listar productos con stock < 15\n";
        cout << "2. Listar usuarios\n";
        cout << "3. Agregar producto al carrito\n";
        cout << "4. Ver carrito actual\n";
        cout << "5. Guardar carrito\n";
        cout << "6. Ver carrito guardado\n";
        cout << "7. REPORTES\n";
        cout << "0. Salir\n";
        cout << "Seleccione: ";
        cin >> opcion;

        switch (opcion) {

        case 7: {
            int r;
            cout << "\n=== REPORTES ===\n";
            cout << "1. Top 5 menor stock\n";
            cout << "2. Comentarios por fecha\n";
            cout << "3. Precio max/min\n";
            cout << "Seleccione: ";
            cin >> r;

            if (r == 1) reporteTop5Stock(productos);
            else if (r == 2) reporteComentariosPorFecha(comentarios);
            else if (r == 3) reporteMaxMinPrecio(productos);
            else cout << "Opción inválida.\n";
            break;
        }

        default:
            break;
        }

    } while (opcion != 0);

    return 0;
}

