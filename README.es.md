# Simulación de protocolo ARQ (Stop-and-Wait) en C++

Simula la transmisión de paquetes con un canal no confiable: pérdida de paquetes, paquetes con errores (NACK),
*timeouts* y retransmisión con un número máximo de intentos.

```bash
g++ main.cpp -o arq && ./arq
```
