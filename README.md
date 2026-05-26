# Proyecto miniHTTPd

miniHTTPd es un servidor web HTTP minimalista y concurrente escrito completamente en lenguaje C. Está diseñado con fines educativos para servir archivos estáticos respondiendo a peticiones HTTP `GET`.

## Estructura del Proyecto

El proyecto está organizado en los siguientes directorios y archivos principales:

- `/src`: Contiene todo el código fuente en C (manejo de sockets, parseo de HTTP, gestión de archivos y tipos MIME).
- `/include`: Contiene los archivos de cabecera (`.h`) con las definiciones de las estructuras y funciones.
- `/www`: Actúa como la raíz del documento web (document root). Aquí se almacenan los archivos estáticos (HTML, CSS, imágenes, etc.) que el servidor entrega a los clientes.
- `Makefile`: Archivo de configuración para compilar y construir automáticamente el proyecto.

## Manejo de Concurrencia con `epoll`

A diferencia de los servidores web tradicionales básicos que crean un nuevo hilo (thread) o proceso (fork) por cada cliente que se conecta, **miniHTTPd utiliza `epoll`**.

`epoll` es una API del kernel de Linux altamente escalable para el manejo de I/O por eventos. En conjunto con **sockets no bloqueantes**, permite monitorizar múltiples conexiones a través de un solo hilo de ejecución. En lugar de quedarse "esperando" (bloqueado) a que un cliente envíe o reciba información, el servidor le pide a `epoll` que le notifique de forma asíncrona solo cuando hay datos listos en algún socket. Esto maximiza el rendimiento y minimiza el consumo de memoria y CPU.

## Flujo del Programa

El funcionamiento interno del servidor sigue este ciclo:

1. **Inicialización**: Se crea el socket principal de escucha (generalmente en el puerto `8080`), se configura para reutilizar la dirección y se establece como no bloqueante.
2. **Registro en epoll**: El socket del servidor se añade a la instancia principal de monitoreo de `epoll`.
3. **Bucle de Eventos (Event Loop)**: El programa entra en un ciclo infinito donde se llama a `epoll_wait()`, lo que suspende el programa hasta que ocurra un evento en alguno de los sockets vigilados.
4. **Nuevas Conexiones**: Si ocurre un evento en el socket principal del servidor, significa que un nuevo usuario intenta conectarse. El servidor acepta la conexión y añade este nuevo socket del cliente a la lista de vigilancia de `epoll`.
5. **Peticiones HTTP**: Si el evento ocurre en un socket de cliente, el servidor lee los datos en un búfer. Analiza sintácticamente (parsea) la petición HTTP para extraer el método (GET), la ruta deseada y los encabezados. Además, sanitiza la ruta para evitar brechas de seguridad (como *Directory Traversal*).
6. **Respuesta**: El servidor busca el recurso solicitado en el directorio `/www`. Si lo encuentra, determina su Tipo MIME y despacha el archivo acompañado de las cabeceras HTTP de respuesta (por ejemplo, `200 OK`). Si el archivo no existe o ocurre un problema, devuelve un error HTTP (por ejemplo, `404 Not Found`).
7. **Limpieza**: Cuando la transacción termina o el cliente se desconecta de forma inesperada, el servidor elimina el registro del cliente de `epoll` y cierra su socket para liberar recursos.
