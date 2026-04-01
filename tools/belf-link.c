#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// تعريف الـ Header الخاص بـ BigOS (BELF)
typedef struct {
    uint8_t  magic[4];     // "BELF"
    uint32_t version;      // 0x00000001
    uint64_t elf_size;     // حجم ملف ELF الأصلي
    uint64_t sig_offset;   // موقع التوقيع الرقمي
    uint8_t  reserved[8];  // حجز للمستقبل
} belf_header_t;

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("BigOS BELF Linker/Signer v0.1\n");
        printf("Usage: %s <input.elf> <output.belf>\n", argv[0]);
        return 1;
    }

    const char* input_path = argv[1];
    const char* output_path = argv[2];

    FILE *in = fopen(input_path, "rb");
    if (!in) {
        perror("Error opening input file");
        return 1;
    }

    FILE *out = fopen(output_path, "wb");
    if (!out) {
        perror("Error opening output file");
        fclose(in);
        return 1;
    }

    // 1. حساب حجم الملف الأصلي
    fseek(in, 0, SEEK_END);
    long elf_size = ftell(in);
    fseek(in, 0, SEEK_SET);

    // 2. إعداد الـ Header
    belf_header_t header;
    memcpy(header.magic, "BELF", 4);
    header.version = 1;
    header.elf_size = (uint64_t)elf_size;
    header.sig_offset = sizeof(belf_header_t) + elf_size;
    memset(header.reserved, 0, 8);

    // 3. كتابة الـ Header
    fwrite(&header, sizeof(belf_header_t), 1, out);

    // 4. نسخ بيانات الـ ELF الأصلي
    uint8_t *buffer = malloc(elf_size);
    if (!buffer) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    fread(buffer, 1, elf_size, in);
    fwrite(buffer, 1, elf_size, out);

    // 5. إضافة التوقيع الرقمي (Signature)
    // حالياً نضع 64 بايت كـ Padding أو توقيع وهمي حتى تنهي خوارزمية التشفير الخاصة بك
    uint8_t signature[64];
    memset(signature, 0x1A, 64); // علامة وهمية 0x1A
    fwrite(signature, 1, 64, out);

    printf("[BELF] Success: %s (ELF: %ld bytes) -> %s\n", input_path, elf_size, output_path);

    free(buffer);
    fclose(in);
    fclose(out);

    return 0;
}

