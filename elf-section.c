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


char*  print_flags(Elf32_Word flags) {
    if (flags & 0x1)     return ("W");
    if (flags & 0x2)     return ("A");
    if (flags & 0x4)     return ("X");
    if (flags & 0x10)    return ("M");
    if (flags & 0x20)    return ("S");
    if (flags & 0x40)    return ("I");
    if (flags & 0x80)    return ("L");
    if (flags & 0x100)   return  ("O");
    if (flags & 0x200 )  return  ("G");
    if (flags & 0x400 )  return  ("T");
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
     printf("%d", info.st_size );


     const char *map = mmap(NULL, info.st_size, PROT_READ, MAP_SHARED, file_descriptor, 0);
  
    printf("path: %s\n", argv[1]);
    Elf64_Ehdr *header;
	header = (Elf64_Ehdr *)map;
    printf("Magic:");
   for (int i  =0 ; i < 16 ; i ++)
   {
    printf(" %02x", header->e_ident[i]);
   }
       printf("\n");

     
    printf("Class: %s\n",(header->e_ident[EI_CLASS] == ELFCLASS64) ? "64-bit" : "32-bit");
    printf("Data:  %s\n",(header->e_ident[EI_DATA] == ELFDATA2LSB  ) ? "little-endian" : "big-endian"); 
    printf("Version:  %s\n",(header->e_ident[EI_VERSION] == EV_CURRENT   ) ? "1" : "unkown"); 
     switch (header->e_machine) {
                    case EM_X86_64: printf("Machine: x86_64\n"); break;
                    case EM_386:    printf("Machine: i386\n"); break;
                    case EM_ARM:    printf("Machine: ARM\n"); break;
                    default:        printf("Machine: unknown (%d)\n", header->e_machine);
      }
    
    switch(header->e_ident[EI_OSABI]) {
        case ELFOSABI_SYSV:    printf("OS/ABI: UNIX - System V\n"); break;
        case ELFOSABI_LINUX:   printf("OS/ABI: Linux\n"); break;
        default:               printf("OS/ABI: Unknown (%d)\n", header->e_ident[EI_OSABI]); break;
    }
   printf("ABI Version: %d\n", header->e_ident[EI_ABIVERSION]);

   switch(header->e_type) {
        case ET_EXEC: printf("Type: EXEC (Executable file)\n"); break;
        case ET_DYN:  printf("Type: DYN (Shared object / PIE)\n"); break;
        default:      printf("Type: Unknown (%d)\n", header->e_type); break;
    }
  printf("Entry point address: 0x%lx\n", header->e_entry);
  printf("Start of program headers:          %ld\n", header->e_phoff );//64 (bytes into file)
  printf("Start of section headers:          %ld\n", header->e_shoff );//156712 (bytes into file)
  printf("Flags:                             %0x%x\n", header->e_flags );//0x0
  printf("Size of this header:               %ld\n", header->e_ehsize );//64 (bytes)
  printf("Size of program headers:           %ld\n", header-> e_phentsize);//56 (bytes)
  printf("Number of program headers:         %ld\n", header->e_phnum );//14
  printf("Size of section headers:           %ld\n", header->e_shentsize );//64 (bytes)
  printf("Number of section headers:         %ld\n", header->e_shnum );//30
  printf("Section header string table index: %ld\n", header->e_shstrndx );
    
   Elf64_Shdr *shdrs = (Elf64_Shdr *)(map + header->e_shoff);
   Elf64_Shdr *shstr_shdr = &shdrs[header->e_shstrndx];
   char *shstrtab = (char *)(map + shstr_shdr->sh_offset);


  printf("Name   type   flags   addr offset  size link  info   align  entsize\n");
for (int i = 0; i < header->e_shnum; i++) {
    char *name = shstrtab + shdrs[i].sh_name;
    char *type = get_section_type(shdrs[i].sh_type);
    printf("[%2d] %-15s   %-10s   %s   0x%08x   0x%08x   0x%08x : %u : %u : %u : %u\n",
       i,
       name,
       type,
       print_flags(shdrs[i].sh_flags),
       shdrs[i].sh_addr,
       shdrs[i].sh_offset,
       shdrs[i].sh_size,
       shdrs[i].sh_link,
       shdrs[i].sh_info,
       shdrs[i].sh_addralign,
       shdrs[i].sh_entsize);


    }

    
     


  return 0;


}
