#include "baidoxe.h"
#include <iostream>
#include <stdexcept>


int main() {
    BaiDoXe::lamMoiFile("ve.txt"); // dọn file cũ từ run trước
    BaiDoXe bai;
    menuChinh(bai);
    return 0;
}
