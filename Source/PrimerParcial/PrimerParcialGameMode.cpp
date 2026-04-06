#include "PrimerParcialGameMode.h"
#include "MurosMoviles.h"
#include "MurosAltos.h"
#include "MurosTrampa.h"

// Includes de la Parte I
#include "Enemigo.h"
#include "EnemigoTerrestre.h"
#include "EnemigoAereo.h"

APrimerParcialGameMode::APrimerParcialGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
}

void APrimerParcialGameMode::BeginPlay()
{
    Super::BeginPlay();

    UWorld* Mundo = GetWorld();
    if (Mundo)
    {
        // =========================================================
        // PARTE I: INSTANCIACIÓN DE JERARQUÍA DE NAVES / ENEMIGOS
        // =========================================================

        // Los colocamos en Y = 1000 para que aparezcan frente a los muros sin chocar
        float PosicionYEnemigos = 1000.0f;

        // 1. Instancia de la Clase Padre (Enemigo - Dona Circular)
        AEnemigo* NuevoEnemigoBase = Mundo->SpawnActor<AEnemigo>(
            AEnemigo::StaticClass(), FVector(0.0f, PosicionYEnemigos, 150.0f), FRotator::ZeroRotator);

        // 2. Instancia de Clase Hija 1 (Terrestre - Cono ZigZag)
        AEnemigoTerrestre* NuevoTerrestre = Mundo->SpawnActor<AEnemigoTerrestre>(
            AEnemigoTerrestre::StaticClass(), FVector(-300.0f, PosicionYEnemigos, 100.0f), FRotator::ZeroRotator);

        // 3. Instancia de Clase Hija 2 (Aereo - Esfera Arriba/Abajo)
        AEnemigoAereo* NuevoAereo = Mundo->SpawnActor<AEnemigoAereo>(
            AEnemigoAereo::StaticClass(), FVector(600.0f, PosicionYEnemigos, 400.0f), FRotator::ZeroRotator);

        // Los guardamos en el TArray de Enemigos
        if (NuevoEnemigoBase) ContenedorEnemigos.Add(NuevoEnemigoBase);
        if (NuevoTerrestre) ContenedorEnemigos.Add(NuevoTerrestre);
        if (NuevoAereo) ContenedorEnemigos.Add(NuevoAereo);


        // =========================================================
        // PARTE II: GENERACIÓN DE LABERINTO AVANZADO (Mezclado e Invertido)
        // =========================================================

        float AlturaSpawn = 150.0f;
        float ColumnasX[3] = { -500.0f, 0.0f, 500.0f };
        float DistanciaY = -400.0f;

        for (int i = 0; i < 4; i++)
        {
            float PosicionYActual = -200.0f + (i * DistanciaY);

            int ColMovil = i % 3;
            int ColAlto = (i + 1) % 3;
            int ColTrampa = (i + 2) % 3;

            // 1. Spawneamos el Muro Móvil (Rectángulo) - Rotación Normal
            FVector PosMovil = FVector(ColumnasX[ColMovil], PosicionYActual, AlturaSpawn);
            AMurosMoviles* NuevoMovil = Mundo->SpawnActor<AMurosMoviles>(AMurosMoviles::StaticClass(), PosMovil, FRotator::ZeroRotator);
            if (NuevoMovil) ContenedorMuros.Add(NuevoMovil);

            // 2. Spawneamos el Muro Alto (Desaparece/Reaparece)
// Definimos cuánto queremos moverlo a la derecha (ejemplo: 100 unidades)
            float DesplazamientoDerecha = 150.0f;

            // Sumamos el desplazamiento a la posición X original
            FVector PosAlto = FVector(ColumnasX[ColAlto] + DesplazamientoDerecha, PosicionYActual, AlturaSpawn);

            // --- CAMBIO DE GENERACIÓN: INVERTIMOS LA ORIENTACIÓN ---
            // Creamos un rotador que gira 180 grados en el eje Z (Yaw)
            FRotator RotacionInvertida = FRotator(0.0f, 180.0f, 0.0f);

            // Usamos la RotacionInvertida en lugar de ZeroRotator
            AMurosAltos* NuevoAlto = Mundo->SpawnActor<AMurosAltos>(AMurosAltos::StaticClass(), PosAlto, RotacionInvertida);
            if (NuevoAlto) ContenedorMuros.Add(NuevoAlto);

            // 3. Spawneamos el Muro Trampa (Cilindro Rodante) - Rotación Normal (la rotación horizontal ya está en su constructor)
            FVector PosTrampa = FVector(ColumnasX[ColTrampa], PosicionYActual, AlturaSpawn);
            AMurosTrampa* NuevoTrampa = Mundo->SpawnActor<AMurosTrampa>(AMurosTrampa::StaticClass(), PosTrampa, FRotator::ZeroRotator);
            if (NuevoTrampa) ContenedorMuros.Add(NuevoTrampa);
        }
    }
}