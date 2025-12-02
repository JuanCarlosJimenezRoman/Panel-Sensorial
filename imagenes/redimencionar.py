import os
from PIL import Image

def procesar_imagenes(carpeta_entrada, carpeta_salida, nuevo_tamano):
    """
    Busca imágenes en carpeta_entrada, las redimensiona y las guarda 
    en formato BMP de 24 bits en carpeta_salida.
    """
    
    # 1. Crear la carpeta de salida si no existe
    if not os.path.exists(carpeta_salida):
        os.makedirs(carpeta_salida)
        print(f"✅ Carpeta de salida creada: {carpeta_salida}")

    contador_procesadas = 0
    
    # 2. Iterar sobre todos los archivos en la carpeta de entrada
    for nombre_archivo in os.listdir(carpeta_entrada):
        ruta_entrada = os.path.join(carpeta_entrada, nombre_archivo)
        
        # 3. Verificar que sea un archivo
        if os.path.isfile(ruta_entrada):
            try:
                # Abrir la imagen
                img = Image.open(ruta_entrada)
                
                # 4. Redimensionar la imagen
                img_redimensionada = img.resize(nuevo_tamano)
                
                # 5. Definir el nombre y la ruta de salida
                # Cambiamos la extensión a .bmp
                nombre_base = os.path.splitext(nombre_archivo)[0]
                nombre_salida = f"{nombre_base}.bmp"
                ruta_salida = os.path.join(carpeta_salida, nombre_salida)
                
                # 6. Guardar la imagen en formato BMP (24 bits = modo 'RGB')
                # Forzar el modo 'RGB' asegura 24 bits de color.
                img_redimensionada.convert('RGB').save(ruta_salida, format='BMP')
                
                print(f"✨ Procesado: '{nombre_archivo}' -> '{nombre_salida}'")
                contador_procesadas += 1

            except Exception as e:
                # Manejar archivos que no son imágenes o están corruptos
                print(f"❌ ERROR al procesar '{nombre_archivo}': {e}")

    print(f"\n--- Resumen ---")
    print(f"Total de imágenes procesadas: {contador_procesadas}")
    print(f"Las imágenes se guardaron en: {os.path.abspath(carpeta_salida)}")


# --- Configuración del Script ---

# 1. Carpeta donde están tus imágenes originales (ej. 'fotos_originales')
CARPETA_ORIGEN = 'imagenes' 

# 2. Carpeta donde se guardarán las imágenes procesadas (ej. 'fotos_bmp_320x240')
CARPETA_DESTINO = 'output_bmp'

# 3. El nuevo tamaño (ancho, alto) en píxeles.
TAMANO_NUEVO = (320, 240) # 320px de ancho y 240px de alto

# Ejecutar la función principal
if __name__ == "__main__":
    procesar_imagenes(CARPETA_ORIGEN, CARPETA_DESTINO, TAMANO_NUEVO)