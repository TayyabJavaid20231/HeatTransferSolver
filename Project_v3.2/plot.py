import numpy as np
import matplotlib.pyplot as plt

# Load data from CSV file
data = np.genfromtxt('output.csv', delimiter=',')

plt.contourf(data)
plt.colorbar(label='Temp')
plt.xlabel('X')
plt.ylabel('Y')
plt.title('Contour Plot')

plt.savefig("output3.png")
