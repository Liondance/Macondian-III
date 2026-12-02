# The Macondian - Tercera Edición

## Parte I - Análisis y síntesis de flujos de datos

No hay mucho que añadir aquí. Lean el archivo en formato Markdown (.md) titulado "Macondian III". Es, de hecho, el primer documento que todos deberían leer; en él se indica qué leer y en qué orden. Lean todo con la intención de entender y el propósito de rescatar a Claudia. La "Serie Macondian" está diseñada para que los estudiantes desarrollen su capacidad de razonamiento en múltiples niveles: desde investigación y comprensión, pasando por derivación de especificaciones lógicas y formulación de algoritmos, hasta... programación. Como mencionamos en nuestra primera (¿o fue la segunda?) clase, los ingenieros que se desempeñarán mejor en el próximo futuro serán aquellos capaces de aprovechar la IA y evaluar correctamente su trabajo. Esto requiere diversas facultades cognitivas, que van desde la empatía y el sentido común hasta el razonamiento deductivo.

## Parte II - El secuestro de Claudia Molinari

A continuación, presentamos algunos consejos (pasos recomendados) para abordar este desafío.
A modo de transparencia: decidimos dar estos consejos, conjuntamente, hace tres días.
Nos preocupaba que algunos de Uds. pudieran sentirse completamente perdidos.

### Pasos recomendados para enfrentar el reto
 0. No te obsesiones con ***tu*** archivo cifrado (.x): ¡estás perdiendo el tiempo! 
 1. Crea un documento de texto (.txt) de una sola línea. Llamémoslo, por ejemplo, "secreto.txt". 
 2. Encripta (cifra) el documento. ¿Cómo? Lee el código del programa principal. 
 3. En la línea de comando, utiliza el valor 1 para el número de capas. Sí, solo una capa. 
 4. ¿Y qué hay de la "clave"? Como es *tu* experimento, utiliza un número entero positivo que quepa en 16 bits. 
 5. No es obligatorio, pero para mantener la coherencia, nombra el archivo de salida (cifrado) como "secreto.x".
=> Felicitaciones: has alcanzado el primer hito.
 6. Ahora, estudia *todo* el código en *detalle*: asegúrate de entenderlo bien. 
 7. Prueba: ¿eres capaz de encriptar (cifrar), a mano, algunas letras del alfabeto utilizando la misma clave? 
 8. Si la respuesta es *no* (no te mientas a ti mismo), vuelve al paso 6. Si es *sí*...
=> Hito: ahora entiendes cómo funciona el cifrado.
 9. Estudia el algoritmo de cifrado como si la vida de Claudia dependiera de ello.
10. Prueba: ¿eres capaz de cifrar, a mano, utilizando la misma clave, con dos capas?
11. Si la respuesta es no (no te mientas a ti mismo), vuelve al paso 9. Si es sí...
=> Hito: ahora realmente entiendes cómo funciona el cifrado. Por si acaso ...
12. Repite el paso 10 con **4** capas para cifrar las primeras **8** letras de "secreto.txt".
13. ¿Estás ***seguro*** de que puedes generalizar tu razonamiento para cualquier número de capas?
14. Si la respuesta es no (no te mientas a ti mismo), vuelve al paso 12... o al 9. Si es sí...
=> Hito: **¡felicitaciones!**, parece que realmente entiendes cómo funciona el cifrado.
15. Ahora, razona con cuidado para implementar el algoritmo de *descifrado*.
16. Consejo ***de oro***: usa el sentido común y sé inteligente a la hora de probar el descifrado.
...
XX. Pasos omitidos: dar demasiadas pistas arruina el propósito del desafío.
...
SS. ¿Lograste descifrar ***tu*** archivo (tarea) cifrado? ... ¿Ya sabes dónde está Claudia?
FF. Si no es así, vuelve al paso 15. De lo contrario... ¡qué gran día!
=> Hito: **¡felicitaciones!** Envía el mensaje al profesor para que pueda atrapar a esos malnacidos.

Podemos suponer que Dhaker ha acotado la búsqueda de acuerdo a lo siguiente:
la clave de cifrado/descifrado es un número primo en el rango de 8192 a 32768, y...
Dhaker sabe que utilizan 4 capas... ¡ha interrogado (bajo tortura) a un presunto secuestrador!
