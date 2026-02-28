# -*- coding: utf-8 -*-
"""
Created on Fri Oct 31 07:11:12 2025
@author: visikom
"""

import numpy as np
from PIL import Image
import matplotlib.pyplot as plt
import os

file_in = "Jalan.bmp"

basename = os.path.splitext(file_in)[0]

# ====== 1. Load Color ======
img_color = Image.open(file_in).convert("RGB")
arr_color = np.array(img_color)

# ====== 2. Convert to gray ======
arr_gray = np.array(img_color.convert("L"))

# ====== 3. First Contrast Stretch ======
mn, mx = arr_gray.min(), arr_gray.max()
c = ((arr_gray - mn) * (255 / (mx - mn + 1e-8))).astype(np.uint8)

# ====== 4. Histogram analisa background ======
hist, _ = np.histogram(c.flatten(), bins=256, range=[0,255])
idx_max = np.argmax(hist)

if idx_max == 250:
    background = "PUTIH"
elif idx_max < 5:
    background = "HITAM"
else:
    background = "PUTIH"

print("Background Terdeteksi:", background)

# ====== 5. Stretch ulang sesuai background ======
if background == "HITAM":
    low = min(idx_max + 5, 255)
    high = 255
    print("Stretch ulang: batas bawah =", low)
    c = np.clip(c, low, high)
    c = ((c - low) * (255 / (high - low + 1e-8))).astype(np.uint8)

elif background == "PUTIH":
    low = 0
    high = max(idx_max - 5, 0)
    print("Stretch ulang: batas atas =", high)
    c = np.clip(c, low, high)
    c = ((c - low) * (255 / (high - low + 1e-8))).astype(np.uint8)

# ====== 6. Masking rules ======
if background == "PUTIH":
    mask = np.where(c > 250, 255, 0).astype(np.uint8)
else:
    mask = np.where(c < 5, 255, 0).astype(np.uint8)

# ====== 7. Negative Mask ======
maskneg = 255 - mask

# ====== 8. Combine mask with color (OR) ======
mask3 = np.dstack([maskneg, maskneg, maskneg])
citra1 = np.bitwise_and(arr_color, mask3).astype(np.uint8)

# ====== 9. Save ======
#Image.fromarray(c).save(f"{basename}_stretch2.bmp")
Image.fromarray(mask).save(f"{basename}_mask.bmp")
#Image.fromarray(maskneg).save(f"{basename}_maskneg.bmp")
Image.fromarray(citra1).save(f"{basename}_Image.bmp")

print("\n✅ File tersimpan:")
print(f"{basename}_mask.bmp")

print(f"{basename}_Image.bmp\n")

# ====== 10. Display ======
plt.figure(figsize=(12,4))
plt.subplot(141); plt.title("Stretch2"); plt.imshow(c, cmap='gray'); plt.axis('off')
plt.subplot(142); plt.title("Mask"); plt.imshow(mask, cmap='gray'); plt.axis('off')
plt.subplot(143); plt.title("MaskNeg"); plt.imshow(maskneg, cmap='gray'); plt.axis('off')
plt.subplot(144); plt.title("MaskedImg"); plt.imshow(citra1); plt.axis('off')
plt.show()
