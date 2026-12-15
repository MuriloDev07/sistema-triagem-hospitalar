#include <time.h>
#include "atendimento.h"

void atendimento_obter_data_hora_atual(char destino[], int tam_destino) {
    if (destino == NULL || tam_destino <= 0) return;

    time_t agora = time(NULL);
    struct tm *info = localtime(&agora);

    if (info == NULL) {
        destino[0] = '\0';
        return;
    }

    strftime(destino, (size_t)tam_destino, "%d/%m/%Y %H:%M", info);
}

void atendimento_exibir_resumo(const Atendimento *atendimento) {
    
}