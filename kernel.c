/* kernel.c — Base v0.4 */

/* Declarações do Hardware / I/O */
static void outb(unsigned short port, unsigned char val);
static unsigned char inb(unsigned short port);
static void delay_ms(unsigned short ms);

/* Audio PC Speaker */
static void play_sound(unsigned short freq);
static void sound_stop(void);
static void beep(unsigned short freq, unsigned short duration);

/* Teclado e Texto */
static void putchar(char c);
static char getchar(void);
static unsigned short get_key_raw(void);
static void print(const char* s);
static void print_int(int n);
static void set_cursor(unsigned char x, unsigned char y);
static void clear_screen(void);
static int strcmp(const char* s1, const char* s2);
static void read_line(char* buffer, int max_len);
/* Vars */
static int hacktry = 0;
/* Ponto de Entrada do Kernel */
__attribute__((section(".text._start")))
void _start(void) {
    char input[64];

    clear_screen();
    beep(1000, 50);
    beep(1500, 80);

    print("==================================================\r\n");
    print("  HackMeIfYouCan v0.4 (VGA + Som + Dark Mode + Apps)\r\n");
    print("==================================================\r\n");
    print("Comandos: help, cls, ver\r\n\r\n");

    while (1) {
        print("HackIfYouCan> ");
        read_line(input, 64);

        if (strcmp(input, "help") == 0 && hacktry==0) {
            print("Comandos disponiveis:\r\n");
            print("  help      - Lista os comandos\r\n");
            print("  cls       - Limpa o ecra\r\n");
            print("  ver       - Versao do Kernel\r\n");
            print("  hack      - Hack me\r\n");
        }
        if (strcmp(input, "help") == 0 && hacktry == 1) {
            print("Hacking commands:\r\n");
            print("  help      - Lista os comandos\r\n");
            print("  wdcheckhd - Limpa o ecra\r\n");
            print("  ver       - Versao do Kernel\r\n");
            print("  unhack    - Unhack me with the password that you fond in discover\r\n");
        }
        else if (strcmp(input, "cls") == 0 && hacktry==0) {
            clear_screen();
        }
        else if (strcmp(input, "ver") == 0 && hacktry == 0) {
            print("HackMeIfYouCan (HMIYC) v0.4 (16-bit Multimedia Kernel)\r\n");
        }
        else if (strcmp(input, "ver") == 0 && hacktry == 1) {
            print("HackMeIfYouCan (HMIYC) Kernel Lockdown v0.4 (16-bit Multimedia Kernel)\r\n");
        }
        else if (strcmp(input, "hack") == 0 && hacktry == 0) {
            print("You can't hack me, because i destroyed all commands\r\n");
            hacktry = 1;
        }
        else if (strcmp(input, "wdcheckhd") == 0 && hacktry == 1) {
            clear_screen();
        }
        else if (strcmp(input, "discover") == 0 && hacktry == 1) {
            print("Say the verity, you hacked me: ");
            char linha[128];
            read_line(linha, sizeof(linha));
            if (strcmp(linha, "yes") == 0) {
                print("You are honest, your password is 8579honest\r\n");
            }
            else {
                print("Your password is 6512honest\r\n");
            }
        }
        else if (strcmp(input, "hacked") == 0) {
            print("Your hack number is: ");
            print_int(hacktry);
            print(" (all commands can see this number, and all commands only run from an specific number)\r\n");
        }
        else if (strcmp(input, "unhack") == 0 && hacktry == 1) {
            print("Say the password: ");
            char linha[128];
            read_line(linha, sizeof(linha));
            if (strcmp(linha, "8579honest") == 0) {
                print("You are honest, you ave been unlocked!!!\r\n");
                hacktry = 0;
            }
            else if (strcmp(linha, "6512honest") == 0){
                print("You are not honest, all commands are locked for ever!!!\r\n");
                hacktry = 666;
            }
        }
        else if (input[0] != '\0') {
            print("Comando invalido: '");
            print(input);
            print("'\r\n");
        }
    }
}

/* --- HARDWARE I/O, SOM & SISTEMA --- */

static void outb(unsigned short port, unsigned char val) {
    __asm__ __volatile__("outb %%al, %%dx" : : "a"(val), "d"(port));
}

static unsigned char inb(unsigned short port) {
    unsigned char val;
    __asm__ __volatile__("inb %%dx, %%al" : "=a"(val) : "d"(port));
    return val;
}

static void delay_ms(unsigned short ms) {
    while (ms--) {
        __asm__ __volatile__(
            "movb $0x86, %%ah\n\t"
            "movw $0x0000, %%cx\n\t"
            "movw $0x03E8, %%dx\n\t"
            "int $0x15"
            : : : "ax", "cx", "dx"
        );
    }
}


static void play_sound(unsigned short freq) {
    if (freq == 0) return;
    unsigned short div = (unsigned short)(1193180 / freq);
    outb(0x43, 0xB6);
    outb(0x42, (unsigned char)(div & 0xFF));
    outb(0x42, (unsigned char)((div >> 8) & 0xFF));
    unsigned char tmp = inb(0x61);
    if ((tmp & 3) != 3) {
        outb(0x61, tmp | 3);
    }
}

static void sound_stop(void) {
    unsigned char tmp = inb(0x61);
    outb(0x61, tmp & 0xFC);
}

static void beep(unsigned short freq, unsigned short duration) {
    play_sound(freq);
    delay_ms(duration);
    sound_stop();
}

/* --- OUTRAS FUNÇÕES E UTILITÁRIOS --- */

static void putchar(char c) {
    __asm__ __volatile__(
        "int $0x10"
        : : "a"((unsigned short)(0x0e00 | (unsigned char)c)), "b"(0)
    );
}

static unsigned short get_key_raw(void) {
    unsigned short ax;
    __asm__ __volatile__("movb $0x00, %%ah\n\tint $0x16" : "=a"(ax));
    return ax;
}

static char getchar(void) { return (char)(get_key_raw() & 0xFF); }

static void print(const char* s) { while (*s) putchar(*s++); }
static void print_int(int n) {
    char buf[12];
    int i = 0;
    unsigned int u;

    if (n < 0) {
        putchar('-');
        u = (unsigned int)(-(n + 1)) + 1u;
    }
    else {
        u = (unsigned int)n;
    }

    if (u == 0) {
        putchar('0');
        return;
    }

    while (u > 0 && i < (int)sizeof(buf)) {
        buf[i++] = (char)('0' + (u % 10u));
        u /= 10u;
    }

    while (i > 0) {
        putchar(buf[--i]);
    }
}
static void set_cursor(unsigned char x, unsigned char y) {
    __asm__ __volatile__(
        "movb $0x02, %%ah\n\tmovb $0, %%bh\n\tint $0x10"
        : : "d"((unsigned short)((y << 8) | x))
    );
}

static void clear_screen(void) {
    __asm__ __volatile__(
        "movw $0x0600, %%ax\n\tmovb $0x07, %%bh\n\tmovw $0x0000, %%cx\n\tmovw $0x184f, %%dx\n\tint $0x10"
        : : : "ax", "bx", "cx", "dx"
    );
    set_cursor(0, 0);
}

static int strcmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) { s1++; s2++; }
    return *(unsigned char*)s1 - *(unsigned char*)s2;
}
static void read_line(char* buffer, int max_len) {
    int i = 0;
    while (i < max_len - 1) {
        char c = getchar();
        if (c == '\r' || c == '\n') { putchar('\r'); putchar('\n'); break; }
        else if (c == 8 || c == 127) { if (i > 0) { i--; print("\b \b"); } }
        else if (c >= 32 && c <= 126) { buffer[i++] = c; putchar(c); }
    }
    buffer[i] = '\0';
}