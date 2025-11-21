import cv2
import numpy as np

# =================================================
# CẤU HÌNH
# =================================================
# Thay IP của bạn vào đây.
# Lưu ý: Thường stream nằm ở cổng 81 (/stream)
# Nếu không chạy, hãy thử bỏ :81 đi
camera_url = 'http://192.168.2.35:81/stream'
# Tên file bộ não (phải để cùng thư mục với file code này)
cascade_src = 'cars.xml'
# =================================================

# 1. Load bộ não nhận diện xe
car_cascade = cv2.CascadeClassifier(cascade_src)

# 2. Kết nối đến Camera ESP32
cap = cv2.VideoCapture(camera_url)

if not cap.isOpened():
    print("Không thể kết nối đến Camera! Kiểm tra lại IP hoặc Wifi.")
    exit()

print("Đang chạy... Nhấn phím 'q' để thoát.")

while True:
    # 3. Đọc từng khung hình từ camera
    ret, frame = cap.read()
    
    if not ret:
        print("Mất kết nối hình ảnh!")
        break

    # 4. Chuyển ảnh sang màu xám (AI xử lý ảnh xám nhanh hơn và chính xác hơn)
    gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
    
    # 5. Nhận diện xe ô tô
    # scaleFactor: Độ tỉ mỉ (càng thấp càng soi kỹ nhưng chậm)
    # minNeighbors: Số lượng điểm lân cận để xác nhận là xe
    cars = car_cascade.detectMultiScale(gray, 1.1, 1)
    
    # 6. Vẽ khung chữ nhật quanh xe
    for (x, y, w, h) in cars:
        # Vẽ hình chữ nhật màu ĐỎ (0, 0, 255), nét dày 2
        cv2.rectangle(frame, (x, y), (x+w, y+h), (0, 0, 255), 2)
        # Ghi chữ "Car" lên trên
        cv2.putText(frame, 'Car', (x, y-10), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 0, 255), 2)

    # 7. Hiển thị lên màn hình
    cv2.imshow('He thong nhan dien O to - ESP32', frame)
    
    # Nhấn phím 'q' trên bàn phím để thoát
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

# Dọn dẹp khi tắt
cap.release()
cv2.destroyAllWindows()