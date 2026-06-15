import math

def busca_prof(matriz, no, temp):

    print(no, end="")
    temp.append(no)

    for j in range(0, len(matriz[0])):
        if (math.isinf(matriz[no][j]) == False and matriz[no][j] != 0):
            if j not in temp:
                temp.append(j)
                print("-")
                busca_prof(matriz, j, temp)         

n = int(input(""))
matriz = []
lst = []

for i in range(0, n):
    for j in range(0, n):
        if(i != j):
            num = input("")

            if "Inf" in num:
                num = float("inf")
            else:
                num = int(num)
        else:
            num = 0
        lst.append(num)
    matriz.append(lst.copy())
    lst.clear()


no = int(input(""))
busca_prof(matriz, no, lst)