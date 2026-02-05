#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <elf.h>

char *get_section_type(uint32_t type) {
    switch(type) {
        case SHT_NULL: return "NULL";
        case SHT_PROGBITS: return "PROGBITS";
        case SHT_SYMTAB: return "SYMTAB";
        case SHT_STRTAB: return "STRTAB";
        case SHT_RELA: return "RELA";
        case SHT_HASH: return "HASH";
        case SHT_DYNAMIC: return "DYNAMIC";
        case SHT_NOTE: return "NOTE";
        case SHT_NOBITS: return "NOBITS";
        case SHT_INIT_ARRAY: return "INIT_ARRAY";
        case SHT_FINI_ARRAY: return "FINI_ARRAY";
        case SHT_GROUP: return "GROUP";
        case SHT_GNU_versym: return "VERSYM";
        default: return "UNKNOWN";
    }
}


const char *get_section_flags(Elf64_Xword flags) {
    static char buf[12];
    int pos = 0;
    if (flags & SHF_WRITE)            buf[pos++] = 'W';
    if (flags & SHF_ALLOC)            buf[pos++] = 'A';
    if (flags & SHF_EXECINSTR)        buf[pos++] = 'X';
    if (flags & SHF_MERGE)            buf[pos++] = 'M';
    if (flags & SHF_STRINGS)          buf[pos++] = 'S';
    if (flags & SHF_INFO_LINK)        buf[pos++] = 'I';
    if (flags & SHF_LINK_ORDER)       buf[pos++] = 'L';
    if (flags & SHF_OS_NONCONFORMING) buf[pos++] = 'O';
    if (flags & SHF_GROUP)            buf[pos++] = 'G';
    if (flags & SHF_TLS)              buf[pos++] = 'T';
    if (flags & SHF_COMPRESSED)       buf[pos++] = 'C';
    if (flags & SHF_EXCLUDE)          buf[pos++] = 'E';
    

    if (pos == 0) buf[pos++] = '-';
    buf[pos] = '\0';
    return buf;
}



int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Missing path\n");
        return 1;
    }
    

    int file_descriptor = open(argv[1], O_RDONLY);
    if (file_descriptor == -1 )
    {
        perror("open");
        return 1;
    }
    struct   stat info;
     if (fstat(file_descriptor,  &info) ==-1)
     {
        printf("%d", errno);
        close (file_descriptor);
     }
   


     const char *map = mmap(NULL, info.st_size, PROT_READ, MAP_SHARED, file_descriptor, 0);
     if (map == MAP_FAILED) {
            perror("mmap");
            close(file_descriptor);
            return 1;
     }


    Elf64_Ehdr *header;
	header = (Elf64_Ehdr *)map;
    
   Elf64_Shdr *shdrs = (Elf64_Shdr *)(map + header->e_shoff); //start of  sections 
   Elf64_Shdr *shstr_shdr = shdrs + header->e_shstrndx;     // pointer to a section header    describes the string table
   char *shstrtab = (char *)(map + shstr_shdr->sh_offset);  // a pointer to the actual bytes of the string table

//typedef struct {
//    Elf32_Word  sh_name;      // Section name (index into string table)
//    Elf32_Word  sh_type;      // Section type
//    Elf32_Word  sh_flags;     // Section flags
//    Elf32_Addr  sh_addr;      // Virtual address in memory
//    Elf32_Off   sh_offset;    // Offset in file
//    Elf32_Word  sh_size;      // Size of section
//    Elf32_Word  sh_link;      // Link to another section
//    Elf32_Word  sh_info;      // Additional section information
//    Elf32_Word  sh_addralign; // Section alignment
//    Elf32_Word  sh_entsize;   // Entry size if section holds table
//} Elf32_Shdr;


printf("Sec#   %-20s  %-13s %-7s %-12s %-12s %-10s %-6s %-6s %-6s %-8s\n\n",
       "Name", "Type", "Flag", "Address", "Offset", "Size",
       "Link", "Info", "Align", "EntSize");



for (int i = 0; i < header->e_shnum; i++) {
    char *name = shstrtab + shdrs[i].sh_name;
  
    printf("[%02d]  %-20s   %-10s   %-5s   0x%08x   0x%08x   0x%08x : %-4u : %-4u : %-4u : %u\n",
       i,
       name,
       get_section_type(shdrs[i].sh_type),
       get_section_flags(shdrs[i].sh_flags),
       shdrs[i].sh_addr,
       shdrs[i].sh_offset,
       shdrs[i].sh_size,
       shdrs[i].sh_link,
       shdrs[i].sh_info,
       shdrs[i].sh_addralign,
       shdrs[i].sh_entsize);


    }


     printf(
        "\nKey to Flags:\n"
        "W (write), A (alloc), X (execute), M (merge), S (strings), I (info),\n"
        "L (link order), O (extra OS processing required), G (group), T (TLS),\n"
        "C (compressed), x (unknown), o (OS specific), E (exclude),\n"
        "D (mbind), l (large), p (processor specific)\n"
    );


    munmap((void *)map, info.st_size);
    close(file_descriptor);

     
   return 0;





}
