#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_ROOMS 200
#define MAX_BOOKINGS 1000
#define PRICE_SINGLE 250000.0
#define PRICE_DOUBLE 450000.0

#define CURRENT_DAY 4
#define CURRENT_MONTH 12
#define CURRENT_YEAR 2025

typedef struct {
    char roomId[5];
    int type;
    double price;
    int status;
} Room;

typedef struct {
    int bookId;
    char roomId[5];
    char customerName[50];
    int days;
    char checkInDate[11];
    double totalCost;
} Booking;

Room rooms[MAX_ROOMS];
int roomCount = 0;

Booking bookings[MAX_BOOKINGS];
int bookingCount = 0;
int nextBookingId = 1;

char *readLineInput(char *inputString, int size) {
    if (!fgets(inputString, size, stdin)) {
		return NULL;
	}
    size_t len = strlen(inputString);
    
    if (len > 0 && inputString[len - 1] == '\n') {
        inputString[len - 1] = '\0';
        len--;
    }
    
    while (len > 0 && isspace((unsigned char)inputString[len - 1])) {
        inputString[len - 1] = '\0';
        len--;
    }
    
    if (len == (size - 1) && inputString[len] != '\0') {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    
    return inputString;
}

void systemClearScreen(void) {
    system("cls || clear");
}

void pauseForEnter(void) {
    printf("Nhan Enter de tiep tuc...");
    char temp[16];
    readLineInput(temp, sizeof(temp));
}

int containsDigit(const char *s) {
    if (!s) {
		return 0;
	}
    for (int i = 0; s[i] != '\0'; i++) {
        if (isdigit((unsigned char)s[i])){
			return 1;
		}
    }
    return 0;
}

int containsWhitespace(const char *s) {
    if (!s) {
		return 0;
	}
    for (int i = 0; s[i] != '\0'; i++) {
        if (isspace((unsigned char)s[i])) {
			return 1;
		}
    }
    return 0;
}

int readIntegerInput(const char *prompt) {
    char inputStr[64];
    while (1) {
        printf("%s", prompt);
        if (!readLineInput(inputStr, sizeof(inputStr))) {
			return 0;
        }
        char *start = inputStr;
        while (*start && isspace((unsigned char)*start)) {
            start++;
        }
        
        if (strlen(start) == 0) {
            printf("Khong duoc de trong. Thu lai.\n");
            continue;
        }
        
        char *endptr;
        long v = strtol(start, &endptr, 10);
        
        if (*endptr == '\0' && endptr != start) {
            return (int)v;
        }
        printf("Gia tri khong hop le. Nhap mot so nguyen.\n");
    }
}

double readDoubleInput(const char *prompt) {
    char inputStr[64];
    while (1) {
        printf("%s", prompt);
        if (!readLineInput(inputStr, sizeof(inputStr))) {
			return 0.0;
        }
        
        char *start = inputStr;
        while (*start && isspace((unsigned char)*start)) {
            start++;
        }
        
        if (strlen(start) == 0) {
            printf("Khong duoc de trong. Thu lai.\n");
            continue;
        }
        
        char *endptr;
        double v = strtod(start, &endptr);
        
        if (*endptr == '\0' && endptr != start) {
            return v;
        }
        printf("Gia tri khong hop le. Nhap mot so thuc.\n");
    }
}


int findRoomIndexById(const char *roomId) {
    if (!roomId) {
		return -1;
	}
    for (int i = 0; i < roomCount; i++) {
        if (strcmp(rooms[i].roomId, roomId) == 0) {
            return i;
        }
    }
    return -1;
}

int isLeap(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int isFullValidDate(const char *dateStr) {
    if (strlen(dateStr) != 10 || dateStr[2] != '/' || dateStr[5] != '/') {
        return 0; 
    }

    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            continue;
        }
        if (!isdigit((unsigned char)dateStr[i])) {
            return 0;
        }
    }
    
    int d = 0;
    int m = 0;
    int y = 0;

    d = (dateStr[0] - '0') * 10 + (dateStr[1] - '0');
    
    m = (dateStr[3] - '0') * 10 + (dateStr[4] - '0');
    
    y = (dateStr[6] - '0') * 1000 + 
        (dateStr[7] - '0') * 100 + 
        (dateStr[8] - '0') * 10 + 
        (dateStr[9] - '0');

    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (m < 1 || m > 12) {
        return 0;
    }

    if (m == 2 && isLeap(y)) {
        daysInMonth[2] = 29;
    }

    if (d < 1 || d > daysInMonth[m]) {
        return 0;
    }

    if (y < CURRENT_YEAR) {
        return 0; 
    } 
    else if (y == CURRENT_YEAR) {
        if (m < CURRENT_MONTH) {
            return 0; 
        } 
        else if (m == CURRENT_MONTH) {
            if (d < CURRENT_DAY) {
                return 0; 
            }
        }
    }

    return 1;
}

void showMenu(void) {
    printf("\n");
    printf("+----------------- HOTEL MANAGEMENT -----------------+\n");
    printf("|1. F01 - Them phong moi                             |\n");
    printf("|2. F02 - Cap nhat phong                             |\n");
    printf("|3. F03 - Bao tri phong (Khoa)                       |\n");
    printf("|4. F04 - Hien thi danh sach phong                   |\n");
    printf("|5. F05 - Tim phong trong theo loai                  |\n");
    printf("|6. F06 - Sap xep danh sach phong theo gia giam dan  |\n");
    printf("|7. F07 - Check-in (Tao booking)                     |\n");
    printf("|8. F08 - Lich su thue theo phong                    |\n");
    printf("|9. Thoat                                            |\n");
    printf("+----------------------------------------------------+\n");
    printf("Lua chon cua ban (tu 1 - 9): ");
}

void printRoomHeader(void) {
    printf("+------+--------+-----------+-------------+\n");
    printf("| ID   | Type   | Price(VND)| Status      |\n");
    printf("+------+--------+-----------+-------------+\n");
}
void printRoom(const Room r) {
    const char *stype = (r.type == 1) ? "Don" : "Doi";
    const char *sstatus;
    if (r.status == 0) {
        sstatus = "Trong";
    } else if (r.status == 1) {
        sstatus = "Dang o";
    } else {
        sstatus = "Bao tri";
    }
    printf("| %-4s | %-6s | %9.0f | %-11s |\n", r.roomId, stype, r.price, sstatus);
}

int main(void) {
    {
        roomCount = 0;
        bookingCount = 0;
        nextBookingId = 1;

        char *ids[] = {"101", "102", "201", "202", "301"};
        int types[] = {1, 2, 1, 2, 2};
        int total_initial_rooms = sizeof(ids) / sizeof(ids[0]);

        for (int i = 0; i < total_initial_rooms; i++) {
            Room newRoom;
            strncpy(newRoom.roomId, ids[i], sizeof(newRoom.roomId) - 1);
            newRoom.roomId[sizeof(newRoom.roomId)-1] = '\0';
            newRoom.type = types[i];
            newRoom.price = (types[i] == 1) ? PRICE_SINGLE : PRICE_DOUBLE;
            newRoom.status = 0;
            rooms[roomCount++] = newRoom;
        }

        int idx_102 = findRoomIndexById("102");
        if (idx_102 != -1) {
            rooms[idx_102].status = 1;
        }

        int idx_301 = findRoomIndexById("301");
        if (idx_301 != -1) {
            rooms[idx_301].status = 2;
        }
        
        if (idx_102 != -1) {
            Booking initialBooking;
            initialBooking.bookId = nextBookingId++;
            strncpy(initialBooking.roomId, "102", sizeof(initialBooking.roomId));
            strncpy(initialBooking.customerName, "Le Van Anh", sizeof(initialBooking.customerName));
            initialBooking.days = 3;
            strncpy(initialBooking.checkInDate, "27/12/2025", sizeof(initialBooking.checkInDate));
            initialBooking.totalCost = rooms[idx_102].price * initialBooking.days;
            bookings[bookingCount++] = initialBooking;
        }
    }
    char choice[16];
    
    while (1) {
        systemClearScreen();
        showMenu();
        
        if (!readLineInput(choice, sizeof(choice))) {
		    break;
		}

        int opt;
        char *endptr;
        long v = strtol(choice, &endptr, 10);
        if (*endptr == '\0' && endptr != choice && v >= 1 && v <= 9) {
            opt = (int)v;
        } else {
            printf("Lua chon khong hop le. Vui long nhap so tu 1 den 9.\n");
            pauseForEnter();
            continue;
        }
        
        switch (opt) {
            
            case 1: {
                char roomId[16];
                int type;
                int isError = 0;
                printf("--- Them phong moi ---\n");

                while (1) {
                    printf("Nhap roomId (3-4 ky tu, khong chua khoang trang): ");
                    if (!readLineInput(roomId, sizeof(roomId))) {
                        isError = 1;
                        break;
                    }

                    if (strlen(roomId) < 3 || strlen(roomId) > 4 || containsWhitespace(roomId)) {
                        printf("Loi: roomId phai co do dai tu 3 den 4 ky tu va khong chua khoang trang.\n");
                        continue;
                    }
                    
                    if (findRoomIndexById(roomId) != -1) {
                        printf("Loi: roomId da ton tai. Xin vui long nhap lai.\n");
                        continue;
                    }
                    break;
                }
                
                if (isError) {
                    continue;
                }

                while (1) {
                    type = readIntegerInput("Nhap type (1: Don, 2: Doi): ");
                    if (type == 1 || type == 2) {
                        break;
                    }
                    printf("Loi: Type chi co 1 hoac 2.\n");
                }
                
                if (roomCount < MAX_ROOMS) {
                    Room newRoom;
                    strncpy(newRoom.roomId, roomId, sizeof(newRoom.roomId) - 1);
                    newRoom.roomId[sizeof(newRoom.roomId)-1] = '\0';
                    newRoom.type = type;
                    newRoom.price = (type == 1) ? PRICE_SINGLE : PRICE_DOUBLE;
                    newRoom.status = 0;
                    rooms[roomCount++] = newRoom;
                    printf("Them phong thanh cong! Gia phong: %.0f VND/ngay\n", newRoom.price);
                } else {
                    printf("Them phong that bai do da dat gioi han.\n");
                }
                
                pauseForEnter();
                break;
            }
            
            case 2: {
            	char roomId[16];
    			int newType;
                double newPrice;
    			int isError = 0;
    			printf("--- Cap nhat phong ---\n");
    			
    			printf("Nhap roomId: ");
    			if (!readLineInput(roomId, sizeof(roomId))) {
    				isError = 1;
        		} else if (containsWhitespace(roomId)) {
        			printf("Loi: roomId khong duoc chua khoang trang.\n");
        			pauseForEnter();
        			isError = 1;
        	 	}
    
    			if (isError) {
        		    break;
        	 	}
    
    			int idx = findRoomIndexById(roomId);

    			if (idx == -1) {
        			printf("Loi: Khong tim thay phong '%s'!\n", roomId); 
        			pauseForEnter();
        			break;
    			}
    
    			if (rooms[idx].status == 1 || rooms[idx].status == 2) {
        			printf("Loi: Phong dang o trang thai Dang o hoac Bao tri, khong the cap nhat.\n");
        			pauseForEnter();
        			break;
    			}
    
    			printf("Thong tin hien tai:\n");
    			printRoomHeader();
    			printRoom(rooms[idx]);
    			printf("+------+--------+-----------+-------------+\n");

    			while (1) {
    				newType = readIntegerInput("Nhap type moi (1: Don, 2: Doi): ");
        			if (newType == 1 || newType == 2) {
						break;
			    	}
        			printf("Loi: Loai phong chi duoc chon 1 hoac 2!\n"); 
    			}
                
                while (1) {
                    newPrice = readDoubleInput("Nhap gia phong moi (VND, phai > 0): ");
                    if (newPrice > 0) {
                        break;
                    }
                    printf("Loi: Gia phong phai lon hon 0!\n"); 
                }
    
    			rooms[idx].type = newType;
    			rooms[idx].price = newPrice;
    			printf("Cap nhat thong tin phong %s thanh cong!\n", rooms[idx].roomId); 

    			pauseForEnter();
    			break;
            }
            case 3: {
                char roomId[16];
                int isError = 0;
                printf("--- Bao tri (Khoa) phong ---\n");
                
                printf("Nhap roomId: ");
                if (!readLineInput(roomId, sizeof(roomId))) {
                    isError = 1;
                }

                if (isError) {
                    continue;
                }

                int idx = findRoomIndexById(roomId);

                if (idx == -1) {
                    printf("Phong '%s' khong ton tai.\n", roomId);
                } else if (rooms[idx].status == 1) {
                    printf("Phong dang o, khong the khoa.\n");
                } else if (rooms[idx].status == 2) {
                    printf("Phong da o trang thai Bao tri roi.\n");
                } else {
                    rooms[idx].status = 2;
                    printf("Khoa phong thanh cong (trang thai: Bao tri).\n");
                }
                pauseForEnter();
                break;
            }

            case 4: {
                int rowsPerPage = 5;
                if (roomCount == 0) {
                    printf("Chua co phong nao.\n");
                    pauseForEnter();
                    break;
                }
                int page = 0;
                int totalPages = (roomCount + rowsPerPage - 1) / rowsPerPage;
                char command[16];
                while (1) {
                    systemClearScreen();
                    printf("Danh sach phong (Trang %d/%d) - Tong: %d\n", page + 1, totalPages, roomCount);
                    printRoomHeader();
                    int start = page * rowsPerPage;
                    int end = start + rowsPerPage;
                    if (end > roomCount) {
                        end = roomCount;
                    }
                    for (int i = start; i < end; i++) {
                        printRoom(rooms[i]);
                    }
                    printf("+------+--------+-----------+-------------+\n");

                    printf("[n] Trang sau  [p] Trang truoc  [q] Tro lai MENU \nLua chon cua ban: ");
                    if (!readLineInput(command, sizeof(command))) {
                        break;
                    }
                    
                    if (strcmp(command, "n") == 0 || strcmp(command, "N") == 0) {
                        if (page + 1 < totalPages) {
                            page++;
                        }
                    } else if (strcmp(command, "p") == 0 || strcmp(command, "P") == 0) {
                        if (page > 0) {
                            page--;
                        }
                    } else if (strcmp(command, "q") == 0 || strcmp(command, "Q") == 0) {
                        break;
                    } else {
                        printf("Lua chon khong hop le. Vui long nhap 'n', 'p' hoac 'q'.\n");
                        pauseForEnter();
                        continue;
                    }
                }
                break;
            }

            case 5: {
                printf("--- Tim phong trong theo type ---\n");
                int type;
                while (1) {
                    type = readIntegerInput("Nhap type can tim (1 hoac 2): ");
                    if (type == 1 || type == 2) {
                        break;
                    }
                    printf("Type chi co 1 hoac 2.\n");
                }
                
                int found = 0;
                printf("Phong trong loai %s:\n", (type == 1) ? "Don" : "Doi");
                for (int i = 0; i < roomCount; i++) {
                    if (rooms[i].status == 0 && rooms[i].type == type) {
                        if (!found) {
                            printRoomHeader();
                        }
                        printRoom(rooms[i]);
                        found = 1;
                    }
                }
                if (found) {
                    printf("+------+--------+-----------+-------------+\n");
                } else {
                    printf("Khong tim thay phong trong loai %d.\n", type);
                }
                pauseForEnter();
                break;
            }

            case 6: {
                for (int i = 0; i < roomCount - 1; i++) {
                    for (int j = 0; j < roomCount - 1 - i; j++) {
                        if (rooms[j].price < rooms[j+1].price) {
                            Room temp = rooms[j];
                            rooms[j] = rooms[j+1];
                            rooms[j+1] = temp;
                        }
                    }
                }
                printf("Da sap xep danh sach phong theo gia giam dan.\n");
                if (roomCount > 0) {
                    printRoomHeader();
                    for (int i = 0; i < roomCount; i++) {
                        printRoom(rooms[i]);
                    }
                    printf("+------+--------+-----------+-------------+\n");
                } else {
                    printf("Chua co phong nao.\n");
                }

                pauseForEnter();
                break;
            }

            case 7: {
                char roomId[16];
				char customerName[64];
				int days;
				char checkInDate[16];
				int idx_room = -1;
				int isError = 0;
				
				printf("--- Check-in (Tao booking) ---\n");
				while (1) {
					printf("Nhap roomId: ");
					if (!readLineInput(roomId, sizeof(roomId))) {
						isError = 1;
            			break;
        			}

        			idx_room = findRoomIndexById(roomId);

        			if (idx_room == -1) {
            			printf("Loi: Phong '%s' khong ton tai. Vui long nhap lai.\n", roomId);
            			continue;
        			}

        			if (rooms[idx_room].status == 2) {
            			printf("Loi: Phong '%s' dang o trang thai Bao tri, khong the dat. Vui long chon phong khac.\n", roomId);
            			continue;
        			}

        			if (rooms[idx_room].status != 0) {
            			printf("Loi: Phong '%s' khong trong [status=%d]. Vui long chon phong khac.\n", roomId, rooms[idx_room].status);
            			continue;
        			}
        			break;
    			}

    			if (isError) {
				break;
				}
				
    			while (1) {
        			printf("Nhap ten khach hang: ");
        			if (!readLineInput(customerName, sizeof(customerName))) {
            			isError = 1;
            			break;
        			}
        			if (strlen(customerName) == 0) {
            			printf("Loi: Ten khach hang khong duoc rong. Vui long nhap lai.\n");
            			continue;
        			}
        			if (containsDigit(customerName)) {
            			printf("Loi: Ten khach hang khong duoc chua chu so. Vui long nhap lai.\n");
            			continue;
        			}
        			break;
    			}

    			if (isError) break;

    			while (1) {
        			days = readIntegerInput("Nhap so ngay o (nguyen duong): ");
        			if (days > 0 && days <= 365) {
					break;
					}
        			printf("Loi: So ngay chi duoc trong khoang 1 - 365. Vui long nhap lai.\n");
    			}

    			while (1) {
        			printf("Nhap ngay nhan phong (DD/MM/YYYY): ");
        			if (!readLineInput(checkInDate, sizeof(checkInDate))) {
            			isError = 1;
            			break;
        			}
        			if (isFullValidDate(checkInDate)) break;
        				printf("Loi: Ngay thang khong hop le hoac truoc ngay hien tai (%02d/%02d/%d). Vui long nhap lai.\n",
               			CURRENT_DAY, CURRENT_MONTH, CURRENT_YEAR);
    				}

    				if (isError) break;

    				if (bookingCount < MAX_BOOKINGS && idx_room != -1) {
        				Booking newBooking;
        				newBooking.bookId = nextBookingId++;

        				strncpy(newBooking.roomId, roomId, sizeof(newBooking.roomId) - 1);
        				newBooking.roomId[sizeof(newBooking.roomId) - 1] = '\0';

        				strncpy(newBooking.customerName, customerName, sizeof(newBooking.customerName) - 1);
        				newBooking.customerName[sizeof(newBooking.customerName) - 1] = '\0';

        				newBooking.days = days;

        				strncpy(newBooking.checkInDate, checkInDate, sizeof(newBooking.checkInDate) - 1);
        				newBooking.checkInDate[sizeof(newBooking.checkInDate) - 1] = '\0';

        				newBooking.totalCost = rooms[idx_room].price * days;

        				bookings[bookingCount++] = newBooking;
        				rooms[idx_room].status = 1;

        				printf("Check-in thanh cong! Ma dat phong: %d\n", newBooking.bookId);

        				printf("\n---- Hoa don chi tiet ----\n");
        				printf("Phong       : %s\n", newBooking.roomId);
        				printf("Khach hang  : %s\n", newBooking.customerName);
        				printf("Ngay nhan   : %s\n", newBooking.checkInDate);
        				printf("So ngay o   : %d\n", newBooking.days);
        				printf("Tong tien   : %.0f VND\n", newBooking.totalCost);

    				} else {
        				printf("Check-in that bai.\n");
    				}

    			pauseForEnter();
    			break;
			}

            case 8: {
                char roomId[16];
                int isError = 0;
                printf("--- Lich su thue theo phong ---\n");
                
                printf("Nhap roomId: ");
                if (!readLineInput(roomId, sizeof(roomId))) {
                    isError = 1;
                }

                if (isError) {
                    continue;
                }

                int idx_room = findRoomIndexById(roomId);

                if (idx_room == -1) {
                    printf("Room ID '%s' khong ton tai.\n", roomId);
                    pauseForEnter();
                    break;
                }

                int found = 0;
                printf("Lich su thue phong %s:\n", roomId);
                printf("+-------+---------------------------+------------+------+-------------+\n");
                printf("| B.ID  | Customer Name             | Check-in   | Days | Total(VND)  |\n");
                printf("+-------+---------------------------+------------+------+-------------+\n");
                
                for (int i = 0; i < bookingCount; i++) {
                    if (strcmp(bookings[i].roomId, roomId) == 0) {
                        printf("| %-5d | %-25s | %-10s | %-4d | %11.0f |\n",
                            bookings[i].bookId,
                            bookings[i].customerName,
                            bookings[i].checkInDate,
                            bookings[i].days,
                            bookings[i].totalCost);
                        found = 1;
                    }
                }
                
                if (!found) {
                    printf("|                  (Chua co booking cho phong nay)                    |\n");
                }
                
                printf("+-------+---------------------------+------------+------+-------------+\n");
                pauseForEnter();
                break;
            }
            case 9: {
                printf("Thoat chuong trinh quan ly khach san !!! Hen gap lai ban vao lan sau !\n");
                return 0;
            }
            
            default: {
                printf("Lua chon khong hop le!\n");
                pauseForEnter();
                break;
            }
        }
    }
    return 0;
}

