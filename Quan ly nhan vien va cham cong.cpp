#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMP 100
#define MAX_LOG 1000

typedef struct {
	char empId[20];
	char name[50];
	char position[15];
	double baseSalary;
	int workDay;
} Employee;
typedef struct {
	int logId;
	char empId[20];
	char date[20];
	char status[10];
} TimeSheet;

Employee empList[MAX_EMP];
int empCount = 0;
TimeSheet timeSheets[MAX_LOG];
int logCount = 0;

void removeNewLine(char *str) {
	str[strcspn(str, "\n")] = '\0';
}
int isEmpty(const char *str) {
    for(int i = 0; str[i]; i++) {
    	if(!isspace(str[i])) {
        	return 0;
		}
	}  
    return 1;
}
int inputMenuChoice() {
	char buf[50];
	int choice;
	while(1) {
        printf("Nhap lua chon cua ban: ");
        fgets(buf, sizeof(buf), stdin);
        removeNewLine(buf);
        if(isEmpty(buf)) {
            printf("=> Lua chon khong hop le!\n");
            continue;
        }
        char extra;
        if(sscanf(buf, "%d %c", &choice, &extra) != 1) {
            printf("=> Lua chon khong hop le!\n");
            continue;
        }
        return choice;
    }
}
void inputString(const char *msg, char *out, int size) {
    printf("%s", msg);
    fgets(out, size, stdin);
    removeNewLine(out);
}
int idExists(const char *id) {
    for(int i = 0; i < empCount; i++) {
    	if(strcmp(empList[i].empId, id) == 0) {
    		return 1;
		}
	}       
    return 0;
}
double inputDouble(const char *msg) {
    char buf[50];
    double val;
    int pos;
    while(1) {
        printf("%s", msg);
        fgets(buf, sizeof(buf), stdin);
        removeNewLine(buf);
        if(isEmpty(buf)) {
            printf("=> Loi: Khong duoc de trong!\n");
            continue;
        }
        if(sscanf(buf, "%lf%n", &val, &pos) != 1) {
            printf("=> Loi: Phai nhap so thuc duong!\n");
            continue;
        }
        while(buf[pos] == ' ') pos++;
        if(buf[pos] != '\0' || val <= 0) {
            printf("=> Loi: Phai nhap so thuc duong!\n");
            continue;
        }
        return val;
    }
}
int inputInt(const char *msg) {
    char buf[50];
    int val;
    int pos;
    while(1) {
        printf("%s", msg);
        fgets(buf, sizeof(buf), stdin);
        removeNewLine(buf);
        if(isEmpty(buf)) {
            printf("=> Loi: Khong duoc de trong!\n");
            continue;
        }
        if(sscanf(buf, "%d%n", &val, &pos) != 1) {
            printf("=> Loi: Phai nhap so nguyen khong am!\n");
            continue;
        }
        while(buf[pos] == ' ') pos++;
        if(buf[pos] != '\0' || val < 0) {
            printf("=> Loi: Phai nhap so nguyen khong am!\n");
            continue;
        }
        return val;
    }
}
void toLowerCase(char *str) {
    int i = 0;
    while(str[i] != '\0') {
        if(str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = str[i] + ('a' - 'A');
        }
        i++;
    }
}
int validateDate(const char *date) {
	int day, month, year;
	if(sscanf(date, "%d/%d/%d", &day, &month, &year) != 3) {
		return 0;
	}
	if(year < 1900 || year > 2030) {
		return 0;
	}
	if(month < 1 || month > 12) {
        return 0;
    }
	int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if(month == 2) {
		if(year % 400 == 0 || year % 4 == 0 && year % 100 != 0) {
			if(day < 1 || day > 29) {
				return 0;
			}
		} else {
			if(day < 1 || day > 28) {
				return 0;
			}
		}
	} else {
		if(day < 1 || day > daysInMonth[month - 1]) {
			return 0;
		}
	}
	return 1;
}
int isCheckedIn(const char *empId, const char *date) {
	for(int i = 0; i < logCount; i++) {
        if(strcmp(timeSheets[i].empId, empId) == 0 &&
           strcmp(timeSheets[i].date, date) == 0) {
        	return 1;
        }
    }
    return 0;
}

void addEmployee() {
    if(empCount >= MAX_EMP) {
        printf("=> Loi: Danh sach da day!\n");
        return;
    }
    Employee e;
    int valid;
    printf("\n==== THEM NHAN VIEN MOI ====\n");
    do {
        inputString("Nhap ma nhan vien can them: ", e.empId, sizeof(e.empId));
        if(isEmpty(e.empId)) {
            printf("=> Loi: Ma nhan vien khong duoc de trong!\n");
            valid = 0;
        } else if (idExists(e.empId)) {
            printf("=> Loi: Ma nhan vien da ton tai!\n");
            valid = 0;
        } else {
        	valid = 1;
		}
    } while(!valid);
    do {
        inputString("Nhap ten nhan vien: ", e.name, sizeof(e.name));
        if(isEmpty(e.name)) {
            printf("=> Loi: Ten nhan vien khong duoc de trong!\n");
            valid = 0;
        } else {
        	valid = 1;
		}
    } while(!valid);
    do {
        inputString("Nhap chuc vu: ", e.position, sizeof(e.position));
        if(isEmpty(e.position)) {
            printf("=> Loi: Chuc vu khong duoc de trong!\n");
            valid = 0;
        } else {
        	valid = 1;
		}
    } while(!valid);
    e.baseSalary = inputDouble("Nhap luong co ban: ");
    e.workDay    = inputInt("Nhap ngay cong: ");
    empList[empCount++] = e;
    printf("=> Them nhan vien thanh cong!\n");
}
void updateEmployee() {
    char id[20];
    int pos = -1;
    printf("\n==== CAP NHAT HO SO NHAN VIEN ====\n");
    while(1) {
        inputString("Nhap ma nhan vien can cap nhat: ", id, sizeof(id));
        if(isEmpty(id)) {
            printf("=> Loi: Ma nhan vien khong duoc de trong!\n");
            continue;
        }
        break;
    }
    for(int i = 0; i < empCount; i++) {
        if(strcmp(empList[i].empId, id) == 0) {
            pos = i;
            break;
        }
    }
    if(pos == -1) {
	    printf("=> Khong tim thay nhan vien co ma '%s'!\n", id);
	    return;
	}
    printf("Dang cap nhat nhan vien: %s\n", empList[pos].name);
    do {
        inputString("Nhap chuc vu moi: ", empList[pos].position, sizeof(empList[pos].position));
        if(isEmpty(empList[pos].position)) {
            printf("=> Loi: Chuc vu moi khong duoc de trong!\n");
            continue;
        }
        break;
    } while(1);
    empList[pos].baseSalary = inputDouble("Nhap luong co ban moi: ");
    printf("=> Cap nhat ho so nhan vien thanh cong!\n");
}
void removeEmployee() {
	char id[20];
	int pos = -1;
	printf("\n==== SA THAI NHAN VIEN ====\n");
	while(1) {
        inputString("Nhap ma nhan vien muon sa thai: ", id, sizeof(id));
        if(isEmpty(id)) {
            printf("=> Loi: Ma nhan vien khong duoc de trong!\n");
            continue;
        }
        break;
    }
    for(int i = 0; i < empCount; i++) {
        if(strcmp(empList[i].empId, id) == 0) {
            pos = i;
            break;
        }
    }
    if(pos == -1) {
        printf("=> Khong tim thay nhan vien co ma '%s'!\n", id);
        return;
    }
    printf("Nhan vien tim thay:\n");
    printf("Ma nhan vien: %s\n", empList[pos].empId);
    printf("Ten nhan vien: %s\n", empList[pos].name);
    printf("Chuc vu: %s\n", empList[pos].position);
    char confirm;
    printf("Ban co chac muon sa thai nhan vien nay? (Y/N): ");
    scanf(" %c", &confirm);
    getchar();
    if(confirm != 'Y' && confirm != 'y') {
        printf("=> Nhan vien khong bi sa thai.\n");
        return;
    }
    for(int i = pos; i < empCount - 1; i++) {
        empList[i] = empList[i + 1];
    }
    empCount--;
    printf("=> Xoa nhan vien thanh cong!\n");
}
void displayList() {
    if(empCount == 0) {
        printf("=> Danh sach nhan vien hien dang trong!\n");
        return;
    }
    int pageSize = 4;
    int totalPages = (empCount + pageSize - 1) / pageSize;
    int currentPage = 1;
    int choice;
    do {
    	int start = (currentPage - 1) * pageSize;
	    int end = start + pageSize;
	    if(end > empCount) {
	        end = empCount;
	    }
	    printf("\n===================== DANH SACH NHAN VIEN =====================\n");
	    printf("Trang %d/%d\n", currentPage, totalPages);
		printf("+------------+----------------------+-----------------+---------------+-----------+\n");
		printf("| Ma NV      | Ten nhan vien        | Chuc vu         | Luong co ban  | Ngay cong |\n");
		printf("+------------+----------------------+-----------------+---------------+-----------+\n");
		for(int i = start; i < end; i++) {
		    printf("| %-10s | %-20s | %-15s | %-13.0lf | %-9d |\n",
		        empList[i].empId,
		        empList[i].name,
		        empList[i].position,
		        empList[i].baseSalary,
		        empList[i].workDay
		    );
		}
		printf("+------------+----------------------+-----------------+---------------+-----------+\n");
		printf("Tong so nhan vien: %d\n", empCount);
		printf("===============================================================\n");
		printf("\n===== CHUYEN TRANG =====\n");
        printf("1. Trang truoc\n");
        printf("2. Trang sau\n");
        printf("3. Thoat va quay ve menu truoc\n");
        printf("Nhap lua chon: ");
        if(scanf("%d", &choice) != 1) {
            while(getchar() != '\n');
            printf("=> Lua chon khong hop le!\n");
            continue;
        }
        getchar();
        switch(choice) {
            case 1:
                if(currentPage > 1) {
                    currentPage--;
                } else {
                    printf("=> Ban dang o trang dau!\n");
                }
                break;
            case 2:
                if(currentPage < totalPages) {
                    currentPage++;
                } else {
                    printf("=> Ban dang o trang cuoi!\n");
                }
                break;
            case 3:
                return;
            default:
                printf("=> Lua chon khong hop le, vui long nhap lai!\n");
        }
	} while(1);
}
void searchEmployee() {
	char name[50];
	int found = 0;
	printf("\n==== TRA CUU NHAN VIEN ====\n");
	while(1) {
        inputString("Nhap ten nhan vien can tim kiem: ", name, sizeof(name));
        if(isEmpty(name)) {
            printf("=> Loi: Ten nhan vien khong duoc de trong!\n");
            continue;
        }
        break;
    }
    printf("Ket qua tim kiem voi tu khoa: '%s'\n", name);
    printf("+------------+----------------------+-----------------+---------------+-----------+\n");
    printf("| Ma NV      | Ten nhan vien        | Chuc vu         | Luong co ban  | Ngay cong |\n");
    printf("+------------+----------------------+-----------------+---------------+-----------+\n");
    toLowerCase(name);
    for(int i = 0; i < empCount; i++) {
    	char empNameLower[50];
	    strcpy(empNameLower, empList[i].name);
	    toLowerCase(empNameLower);
    	if(strstr(empNameLower, name) != NULL) {
    		found = 1;
    		printf("| %-10s | %-20s | %-15s | %-13.0lf | %-9d |\n",
	            empList[i].empId,
	            empList[i].name,
	            empList[i].position,
	            empList[i].baseSalary,
	            empList[i].workDay
			);
		}
	}
	printf("+------------+----------------------+-----------------+---------------+-----------+\n");
	if(!found) {
        printf("=> Khong tim thay nhan vien co ten '%s'!\n", name);
        return;
    }
}
void sortListByBaseSalary() {
	int choice;
    if(empCount == 0) {
        printf("=> Danh sach nhan vien hien dang trong!\n");
        return;
    }
    do {
    	printf("\n==== SAP XEP NHAN VIEN THEO LUONG CO BAN ====\n");
    	printf("1. Tang dan\n");
	    printf("2. Giam dan\n");
	    printf("3. Thoat va quay ve menu truoc\n");
	    printf("Nhap lua chon: ");
	    if(scanf("%d", &choice) != 1) {
	        while(getchar() != '\n');
	        printf("=> Lua chon khong hop le!\n");
	    }
	    getchar();
	    switch(choice) {
	    	case 1:
	    		for(int i = 0; i < empCount - 1; i++) {
	        		for(int j = 0; j < empCount - i - 1; j++) {
	            		if(empList[j].baseSalary > empList[j + 1].baseSalary) {
			                Employee temp = empList[j];
			                empList[j] = empList[j + 1];
			                empList[j + 1] = temp;
	            		}
	        		}
	    		}
	    		displayList();
	    		break;
	    	case 2:
	    		for(int i = 0; i < empCount - 1; i++) {
	        		for(int j = 0; j < empCount - i - 1; j++) {
	            		if(empList[j].baseSalary < empList[j + 1].baseSalary) {
			                Employee temp = empList[j];
			                empList[j] = empList[j + 1];
			                empList[j + 1] = temp;
	            		}
	        		}
	    		}
	    		displayList();
	    		break;
	    	case 3:
	            return;
	        default:
	            printf("=> Lua chon khong hop le, vui long nhap lai!\n");
		}
	} while(1);
}
void checkIn() {
    char checkInEmpId[20];
    char checkInDate[20];
    int pos = -1;
    int statusChoice;
    char statusStr[20];
    printf("\n==== CHAM CONG NGAY ====\n");
    while(1) {
    	inputString("Nhap ma nhan vien: ", checkInEmpId, sizeof(checkInEmpId));
        if(isEmpty(checkInEmpId)) {
            printf("=> Loi: Ma nhan vien khong duoc de trong!\n");
            continue;
        }
        break;
	}
	for(int i = 0; i < empCount; i++) {
        if(strcmp(empList[i].empId, checkInEmpId) == 0) {
            pos = i;
            break;
        }
    }
    if(pos == -1) {
        printf("=> Khong tim thay nhan vien co ma '%s'!\n", checkInEmpId);
        return;
    }
    while(1) {
    	inputString("Nhap ngay cham cong: ", checkInDate, sizeof(checkInDate));
    	if(isEmpty(checkInDate)) {
    		printf("=> Loi: Ngay cham cong khong duoc de trong!\n");
    		continue;
		}
		if(!validateDate(checkInDate)) {
			printf("=> Loi: Ngay cham cong khong hop le!\n");
    		continue;
		}
		break;
	}
	if(isCheckedIn(checkInEmpId, checkInDate)) {
		printf("=> Nhan vien %s da duoc cham cong vao ngay nay roi.\n", checkInEmpId);
		return;
	}
	while(1) {
        printf("\n==== TRANG THAI CHAM CONG ====\n");
        printf("1. Di lam\n");
        printf("2. Nghi lam\n");
        printf("Nhap lua chon: ");
        if(scanf("%d", &statusChoice) != 1) {
            while(getchar() != '\n');
            printf("=> Lua chon khong hop le!\n");
            continue;
        }
        getchar();
        if(statusChoice == 1) {
            strcpy(statusStr, "Di lam");
            empList[pos].workDay++; 
            break;
        } else if(statusChoice == 2) {
            strcpy(statusStr, "Nghi lam");
            break;
        } else {
            printf("=> Lua chon khong hop le!\n");
        }
    }
	TimeSheet t;
	t.logId = logCount + 1;
    strcpy(t.empId, checkInEmpId);
    strcpy(t.date, checkInDate);
    strcpy(t.status, statusStr);
    timeSheets[logCount++] = t;
    printf("=> Cham cong ngay %s cho nhan vien %s thanh cong.\n", checkInDate, checkInEmpId);
}
void viewTimeSheet() {
    char viewEmpId[20];
    int foundEmp = 0;
    int foundLog = 0;
    while(1) {
        inputString("Nhap ma nhan vien can xem bang cong: ", viewEmpId, sizeof(viewEmpId));
        if(isEmpty(viewEmpId)) {
            printf("=> Loi: Ma nhan vien khong duoc de trong!\n");
            continue;
        }
        break;
    }
    for(int i = 0; i < empCount; i++) {
        if(strcmp(empList[i].empId, viewEmpId) == 0) {
            foundEmp = 1;
            break;
        }
    }
    if(!foundEmp) {
        printf("=> Khong tim thay nhan vien co ma '%s'!\n", viewEmpId);
        return;
    }
    printf("\n==== BANG CONG CUA NHAN VIEN: %s ====\n", viewEmpId);
    printf("+--------+------------+------------+\n");
    printf("| ID Log | Ngay cham  | Trang thai |\n");
    printf("+--------+------------+------------+\n");
    for(int i = 0; i < logCount; i++) {
        if(strcmp(timeSheets[i].empId, viewEmpId) == 0) {
            foundLog = 1;
            printf("| %-6d | %-10s | %-10s |\n",
                   timeSheets[i].logId,
                   timeSheets[i].date,
                   timeSheets[i].status);
        }
    }
    printf("+--------+------------+------------+\n");
    if(!foundLog) {
        printf("=> Nhan vien nay chua co ban ghi cham cong nao.\n");
    }
}

int main() {
    empList[empCount++] = (Employee){"NV001", "Nguyen Van A", "Truong phong", 5000000, 15};
    empList[empCount++] = (Employee){"NV002", "Tran Thi B", "Nhan vien", 7500000, 20};
    empList[empCount++] = (Employee){"NV003", "Le Van C", "Nhan vien", 6000000, 18};
    empList[empCount++] = (Employee){"NV004", "Pham Thi D", "Pho phong", 9000000, 22};
	empList[empCount++] = (Employee){"NV005", "Hoang Van E", "Nhan vien", 6500000, 19};
	empList[empCount++] = (Employee){"NV006", "Nguyen Van F", "Ke toan", 8000000, 21};
	empList[empCount++] = (Employee){"NV007", "Tran Thi G", "Nhan su", 7200000, 20};
	empList[empCount++] = (Employee){"NV008", "Le Van H", "Bao ve", 5500000, 26};
	empList[empCount++] = (Employee){"NV009", "Pham Van I", "Nhan vien", 6300000, 17};
	empList[empCount++] = (Employee){"NV010", "Vu Thi K", "Thu quy", 7000000, 23};
	empList[empCount++] = (Employee){"NV011", "Do Van L", "Nhan vien", 6600000, 18};
	empList[empCount++] = (Employee){"NV012", "Nguyen Thi M", "Nhan su", 7500000, 21};
	empList[empCount++] = (Employee){"NV013", "Tran Van N", "Nhan su", 12000000, 24};
	empList[empCount++] = (Employee){"NV014", "Le Thi O", "Marketing", 8500000, 20};
	empList[empCount++] = (Employee){"NV015", "Pham Van P", "Nhan vien", 6800000, 19};
	empList[empCount++] = (Employee){"NV016", "Nguyen Van Q", "Bao tri", 7800000, 22};
	empList[empCount++] = (Employee){"NV017", "Hoang Thi R", "Truong nhom", 9500000, 23};
	empList[empCount++] = (Employee){"NV018", "Tran Van S", "Nhan vien", 6200000, 18};
	empList[empCount++] = (Employee){"NV019", "Le Thi T", "Hanh chinh", 7300000, 20};
	empList[empCount++] = (Employee){"NV020", "Vu Van U", "Nhan vien", 8000000, 22};
    int choice;
    do {
        printf("\n======== MENU QUAN LY NHAN VIEN ========\n");
        printf("1. Them nhan vien moi\n");
        printf("2. Cap nhat ho so nhan vien\n");
        printf("3. Sa thai (Xoa) nhan vien\n");
        printf("4. Hien thi danh sach\n");
        printf("5. Tra cuu (Tim kiem)\n");
        printf("6. Sap xep danh sach\n");
        printf("7. Cham cong\n");
        printf("8. Xem bang cong\n");
        printf("9. Thoat\n");
        choice = inputMenuChoice();
        switch(choice) {
            case 1: 
				addEmployee(); 
				break;
            case 2: 
				updateEmployee(); 
				break;
			case 3:
				removeEmployee();
				break;
            case 4: 
				displayList(); 
				break;
			case 5:
				searchEmployee();
				break;
			case 6:
				sortListByBaseSalary();
				break;
			case 7:
				checkIn();
				break;
			case 8:
				viewTimeSheet();
				break;
            case 9: 
				printf("=> Da thoat chuong trinh.\n"); 
				break;
            default: 
				printf("=> Lua chon khong hop le, vui long nhap lai!\n");
        }
    } while(choice != 9);
    return 0;
}
