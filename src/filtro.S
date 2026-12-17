.section .text
.global incrementarContador
.global convertirASegundos
.global validarConfirmacion

# 1. Suma 1 al contador actual
incrementarContador:
    addi a0, a0, 1
    ret


# 2. Divide los milisegundos entre 1000 para obtener segundos
convertirASegundos:
    li a1, 1000          
    divu a0, a0, a1     
    ret


# 3. Compara el contador (a0) con el limite de muestras (a1)
# Retorna 1 si es mayor o igual (confirmado), o 0 si es menor.
validarConfirmacion:
    bge a0, a1, confirmado  # Si a0 >= a1 --> "confirmado"
    li a0, 0                # carga 0 en a0 (Falso)
    ret
confirmado:
    li a0, 1                # Carga 1 en a0 (Verdadero)
    ret