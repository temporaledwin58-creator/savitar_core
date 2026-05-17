#include <iostream>
#include <fstream>
#include <cstdint>
#include <cstring>
#include <omp.h>
#include <re2/re2.h> // <-- LA LIBRERÍA DEL MODO DIOS DE GOOGLE

#pragma pack(push, 1)

// --- MÓDULOS DE FILTROS CIEGOS (Mantenemos la estructura original) ---
struct FiltroStr {
    int activo;
    int offset;
    char valor[32];
};

struct FiltroRango {
    int activo;
    int offset;
    double min_val;
    double max_val;
};

struct FiltroInt {
    int activo;
    int offset;
    uint32_t valor;
};

struct QueryUniversal {
    int size_registro;
    int offset_estadistica;
    FiltroStr str1;   
    FiltroStr str2;   
    FiltroInt int1;   
    FiltroRango rango1; 
    FiltroRango rango2; 
};

struct Reporte {
    long long encontrados;
    long long conteo_estadistica;
};
#pragma pack(pop)

extern "C" {
    uint8_t* db_chunk = nullptr;
    long long resultados_idx[5000]; 

    // --- ARRAYS PARA GUARDAR RESULTADOS DEL CAZADOR (MODO DIOS) ---
    long long regex_offsets[5000];
    int regex_lengths[5000];

    uint8_t* cargar_db(const char* ruta, long long offset, long long bytes) {
        if (db_chunk) delete[] db_chunk;
        db_chunk = new (std::nothrow) uint8_t[bytes];
        std::ifstream f(ruta, std::ios::binary);
        f.seekg(offset);
        f.read((char*)db_chunk, bytes);
        return db_chunk;
    }

    // --- LA MÁQUINA CIEGA ORIGINAL ---
    Reporte ejecutar_query_ciego(QueryUniversal q, long long n_reg) {
        long long encontrados = 0;
        long long stats = 0;

        #pragma omp parallel for reduction(+:encontrados, stats)
        for (long long i = 0; i < n_reg; ++i) {
            uint8_t* registro = db_chunk + (i * q.size_registro);
            bool match = true;

            if (q.str1.activo && match) {
                if (strstr((char*)(registro + q.str1.offset), q.str1.valor) == nullptr) match = false;
            }
            if (q.str2.activo && match) {
                if (strstr((char*)(registro + q.str2.offset), q.str2.valor) == nullptr) match = false;
            }
            if (q.int1.activo && match) {
                uint32_t val = *(uint32_t*)(registro + q.int1.offset);
                if (val != q.int1.valor) match = false;
            }
            if (q.rango1.activo && match) {
                double val = *(double*)(registro + q.rango1.offset);
                if (val < q.rango1.min_val || val > q.rango1.max_val) match = false;
            }
            if (q.rango2.activo && match) {
                double val = *(double*)(registro + q.rango2.offset);
                if (val < q.rango2.min_val || val > q.rango2.max_val) match = false;
            }

            if (match) {
                if (q.offset_estadistica >= 0) {
                    uint32_t val_stat = *(uint32_t*)(registro + q.offset_estadistica);
                    if (val_stat == 1) stats++; 
                }
                
                #pragma omp critical
                {
                    if (encontrados < 5000) resultados_idx[encontrados] = i;
                }
                encontrados++;
            }
        }
        return {encontrados, stats};
    }

    // --- EL NUEVO CAZADOR ASIMÉTRICO (MODO DIOS) ---
    // Recibe el patrón REGEX y el tamaño del chunk cargado en memoria
    long long cazar_leaks(const char* patron_regex, long long chunk_size) {
        re2::RE2 patron(patron_regex);
        if (!patron.ok()) {
            std::cerr << "[!] Error compilando el motor Regex en C++\n";
            return -1;
        }

        // Convertimos el chunk binario en una "cadena de texto" virtual para RE2
        re2::StringPiece input((const char*)db_chunk, chunk_size);
        re2::StringPiece match;

        long long encontrados = 0;

        // FindAndConsume busca la firma, la extrae y avanza el puntero a la velocidad de la luz
        while (RE2::FindAndConsume(&input, patron, &match)) {
            if (encontrados < 5000) {
                // Calculamos en qué byte exacto del Chunk ocurrió el match
                regex_offsets[encontrados] = match.data() - (const char*)db_chunk;
                regex_lengths[encontrados] = match.length();
            }
            encontrados++;
        }
        return encontrados;
    }

    long long obtener_res(int n) { return resultados_idx[n]; }
    
    // Funciones para que Python pueda leer dónde está la filtración
    long long obtener_regex_offset(int n) { return regex_offsets[n]; }
    int obtener_regex_length(int n) { return regex_lengths[n]; }
    
    uint8_t* obtener_reg_ciego(long long idx, int size_registro) { 
        return db_chunk + (idx * size_registro); 
    }
    
    void liberar() { if (db_chunk) delete[] db_chunk; db_chunk = nullptr; }
}
