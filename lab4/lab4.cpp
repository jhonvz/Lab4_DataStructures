#include <iostream>
#include <filesystem>
#include <string>
#include <sstream>
#include <fstream>
#include "Lz78.h"
#include "Huffman.h"
#include "Estructura.h"
#include "sdes.h"

using namespace std;
namespace fs = filesystem;

#define NOMBRE_ARCHIVO "input.csv"
string rootInput = "D:/code/lab4/lab4/inputs", rootEncrypt = "D:/code/lab4/lab4/encrypted", rootDecrypt = "D:/code/lab4/lab4/decrypted", rootCompress = "D:/code/lab4/lab4/compressed", rootDecompress = "D:/code/lab4/lab4/decompressed",
choiseComp = "compresed", choiseDesc = "decompresed", choiseEncrypt="encrypted", choiseDecrypt = "decrypted";
void WriteFile(string root, string choice, string dpi, int NoFile, string text) {
    string nombreArchivo = "";
    nombreArchivo = choice + "-" + dpi + "-" + to_string(NoFile) + ".txt";
    string rutaArchivo = root + "/" + nombreArchivo;
    ofstream archivo(rutaArchivo);
    archivo << text;
    archivo.close();
}
int main() {
    SistemaPersonas sistema;
    ifstream archivo(NOMBRE_ARCHIVO);
    string linea;
    char delimitador = ',';
    char opcion = ';';
    char desc = ':';
    char info = '"';
    char comp = '[';
    char compf = ']';

    while (getline(archivo, linea))
    {
        stringstream stream(linea);
        string accion, nombre, dpi, letras, fnacimiento, direccion, compamias;
        getline(stream, accion, opcion);
        getline(stream, letras, desc);
        getline(stream, letras, info);
        getline(stream, nombre, info);
        getline(stream, letras, desc);
        getline(stream, letras, info);
        getline(stream, dpi, info);
        getline(stream, letras, desc);
        getline(stream, letras, info);
        getline(stream, fnacimiento, info);
        getline(stream, letras, desc);
        getline(stream, letras, info);
        getline(stream, direccion, info);
        unordered_map<int, string> compamia;
        int indice = 1;
        getline(stream, letras, desc);
        getline(stream, letras, info);
        while (getline(stream, compamias, info)) {
            compamia[indice] = { compamias };
            indice += indice;
            getline(stream, letras, info);
        };
        if (accion == "INSERT") {
            sistema.agregarPersona(dpi, nombre, direccion, fnacimiento, compamia);
        }
        else if (accion == "PATCH") {
            sistema.editarPersona(dpi, nombre, direccion, fnacimiento, compamia);
        }
        else if (accion == "DELETE") {
            sistema.eliminarPersona(dpi);
        }
    }
menu:
    system("cls");
    string buscar = "";
    string axo;
    auto resultados = sistema.buscarPorNombre(buscar);
    int seleccion = 0;
    cout << "=======MENU=======" << endl;
    cout << "1.buscar por nombre" << endl;
    cout << "2.buscar por dpi" << endl;
    cout << "3.salir\n" << endl;
    cout << "ingrese el numero de la opcion que desea elegir:" << endl;
    cin >> seleccion;
    system("cls");
    switch (seleccion)
    {
    case 3:
        return 0;
        break;
    case 1:
        cout << "ingrese el nombre" << endl;
        cin >> axo;
        resultados = sistema.buscarPorNombre(axo);
        for (const auto& p : resultados) {
            cout << "Encontrado: " << p.nombre << ", " << p.dpi << ", " << p.direccion << ", " << p.fecha_nacimiento << endl;
        }
        system("pause");
        goto menu;
        break;
    case 2:
        cout << "ingrese el dpi" << endl;
        cin >> buscar;
        cout << endl;
        Persona* pers = sistema.buscarPorDPI(buscar);
        if (pers) {
            cout << "---DPI encontrado--" << endl;
            cout << "nombre: " << pers->nombre << endl;
            cout << "dpi: " << pers->dpi << endl;
            cout << "direccion: " << pers->direccion << endl;
            cout << "fecha de nacimiento: " << pers->fecha_nacimiento << endl;
            cout << "-----companias-----" << endl;
            for (const auto& par : pers->compania) {
                cout << par.second << endl;
            }
        }
        cout << endl;
        cout << "presione cualquier tecla para cifrar y descifrar las conversaciones de "+pers->nombre+" y comprimir y descomprimir sus cartas"  << endl;
        cin.ignore(); cin.get(); system("cls");
        string dpifile =  "CONV-"+pers->dpi;
        int fileCount = 1;
        for (const auto& entry : fs::directory_iterator(rootInput)) {
            if (entry.is_regular_file()) {
                string nombre_archivo = entry.path().filename().string();
                if (nombre_archivo.find(dpifile) != string::npos) {
                    vector<int> key = { 1, 0, 1, 1, 1, 0, 1, 0, 1, 1 };
                    GeneratorKey generatorKeys(key);
                    SDES sdes;
                    vector<vector<int>> bitsText;
                    vector<int> LeterTextBits;
                    cout << "Conversacion encontrada y cifrada: " << nombre_archivo << endl;
                    nombre_archivo = rootInput + "/" + nombre_archivo;
                    ifstream file(nombre_archivo);
                    stringstream buffer;
                    buffer << file.rdbuf();
                    file.close();
                    string text = buffer.str();
                    string textEncrypted = "";
                    string textDecrypted = "";
                    for (char ch : text) {
                        LeterTextBits = text_to_binari(ch);
                        bitsText.push_back(LeterTextBits);
                    }
                    vector<vector<int>> Encryptbits;
                    vector<int> LeterEncryptBits;
                   for (const auto& vector : bitsText) {
                        LeterEncryptBits = sdes.encrypt(vector, generatorKeys.skey1, generatorKeys.skey2);
                        Encryptbits.push_back(LeterEncryptBits);
                    }
                    for (const auto& vector : Encryptbits) {
                        string ms = binari_to_text(vector);
                         textEncrypted= textEncrypted + ms;
                    }
                    WriteFile(rootEncrypt, choiseEncrypt, pers->dpi, fileCount, textEncrypted);
                    vector<vector<int>> decryptbits;
                    vector<int> LeterdecryptBits;
                   for (const auto& vector : Encryptbits) {
                        LeterdecryptBits = sdes.encrypt(vector, generatorKeys.skey2, generatorKeys.skey1);
                        decryptbits.push_back(LeterdecryptBits);
                    }
                    for (const auto& vector : decryptbits) {
                        string ms = binari_to_text(vector);
                        textDecrypted = textDecrypted + ms;
                    }
                    WriteFile(rootDecrypt, choiseDecrypt, pers->dpi, fileCount, textDecrypted);
                    fileCount = fileCount + 1;
                }
            }
        }
        string dpifileR = "REC-" + pers->dpi;
        int fileCountR = 1;
        for (const auto& entry : fs::directory_iterator(rootInput)) {
            if (entry.is_regular_file()) {
                string nombre_archivo = entry.path().filename().string();
                if (nombre_archivo.find(dpifileR) != string::npos) {
                    cout << "Carta encontrada y comprimida: " << nombre_archivo << endl;
                    nombre_archivo = rootInput + "/" + nombre_archivo;
                    ifstream file(nombre_archivo);
                    stringstream buffer;
                    buffer << file.rdbuf();
                    file.close();
                    string text = buffer.str();
                    string textCompress = "";
                    string compressed = compressLZSS(text);
                    textCompress = compressed;
                    WriteFile(rootCompress, choiseComp, pers->dpi, fileCountR, textCompress);
                    string decompressed = decompressLZSS(compressed);
                    WriteFile(rootDecompress, choiseDesc, pers->dpi, fileCountR, decompressed);
                    fileCountR = fileCountR + 1;
                }
            }
        }
        cout << endl;
        system("pause");
        goto menu;
        break;
    }
    archivo.close();
    return 0;
}