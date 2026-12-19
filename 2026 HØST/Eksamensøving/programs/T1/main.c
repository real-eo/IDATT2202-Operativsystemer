#include <stdio.h>
#include <string.h>
#include <stddef.h>

struct vdisk { unsigned char data[4096]; };

struct handle {
    struct vdisk *disk;
    size_t base, len, pos;
};

// * Abstraction
// The caller never sees `disk->data`; it only sees open/read/write/close.
struct handle vdisk_open(struct vdisk *d, size_t base, size_t len) {
    return (struct handle){ .disk = d, .base = base, .len = len, .pos = 0 };
}

// * Multiplexing
// Two handles share one physical array.
int vdisk_read(struct handle *h, void *buf, size_t n) {
    if (h->pos + n > h->len) return -1;
    memcpy(buf, h->disk->data + h->base + h->pos, n);
    h->pos += n;
    return 0;
}

int vdisk_write(struct handle* h, const char* buffer, size_t bufferLength) {
    if ((h->len) - (h->pos) < bufferLength) return -1;          // ? The region has `len - pos` bytes free, so reject if `bufferLength` exceeds that.
    
    // Write
    for (size_t index = 0; index < bufferLength; ++index) {
        // Write character
        h->disk->data[
            h->base +               // Handle h's base offset
            h->pos                  // Position p inside base offset
        ] = buffer[index];
    
        // Move position
        ++(h->pos);
    }

    return 0;
}

// * Virtualisation
// Same virtual address, different physical byte.
void print_address(struct handle* h, size_t index) {
    if (index > h->len - 1) printf("ERROR! Address out of bounds!");
    printf("virtual %zu -> physical %zu\n", index, h->base + index);
}

int main(void) {
    struct vdisk d = {0};
    struct handle a = vdisk_open(&d, 0, 64);
    struct handle b = vdisk_open(&d, 64, 64);

    const char *msg = "hello";
    vdisk_write(&a, msg, 5);

    char out[64] = {0};   /* big enough for the largest read below */

    // * Virtualisation
    // INSTRUCTIONS: print out the same virtual address (0) for both handles!
    printf("a: ");
    print_address(&a, 0);
    printf("b: ");
    print_address(&b, 0);

    // * Isolation
    // A legal read from b sees b's own bytes, not a's "hello".
    int r1 = vdisk_read(&b, out, 5);
    printf("b read 5: ret=%d, b virtual[0] = %d (expected 0, not 'h'=%d)\n",
           r1, out[0], 'h');

    // Fill b to exactly its end: pos 5 + 59 = 64.
    int r2 = vdisk_read(&b, out, 59);
    printf("b read 59 more: ret=%d (pos now %zu of %zu)\n", r2, b.pos, b.len);

    // Now any read crosses the bound: pos 64 + n > 64.
    int r3 = vdisk_read(&b, out, 5);
    printf("b read 5 past end: ret=%d\n", r3);   /* -1 */

    return 0;
}