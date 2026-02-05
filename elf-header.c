#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <elf.h>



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
       return 1;
    }
   


    const char *map = mmap(NULL, info.st_size, PROT_READ, MAP_SHARED, file_descriptor, 0);
    if (map == MAP_FAILED) {
      perror("mmap");
      close(file_descriptor);
      return 1;
    }
  
    Elf64_Ehdr *header;
	header = (Elf64_Ehdr *)map;


  printf("ELF Header:\n");


 if (header->e_ident[EI_MAG0] != ELFMAG0 || header->e_ident[EI_MAG1] != ELFMAG1 ||header->e_ident[EI_MAG2] != ELFMAG2 || header->e_ident[EI_MAG3] != ELFMAG3) {
        fprintf(stderr, "Not an ELF file\n");
        munmap((void *)map, info.st_size);
        close(file_descriptor);
  return 1;
 }

   printf("Magic:   ");
   for (int i  =0 ; i < 16 ; i ++)
   { 
     printf(" %02x", header->e_ident[i]);
   }
    printf("\n");

     
    printf("%-33s  %s\n","Class:", (header->e_ident[EI_CLASS] == ELFCLASS64) ? "64-bit" : "32-bit");
    printf("%-32s   %s\n", "Data", (header->e_ident[EI_DATA] == ELFDATA2LSB  ) ? "little-endian" : "big-endian"); 
    printf("%-32s   %s\n","Version: ", (header->e_ident[EI_VERSION] == EV_CURRENT   ) ? "1" : "unkown"); 
    switch (header->e_machine) {
                    case EM_X86_64: printf("Machine: %32s\n", "x86_64"); break;
                    case EM_386:    printf("Machine: %32s\n", "i386"); break;
                    case EM_ARM:    printf("Machine: %32s\n", "ARM"); break;
                    default:        printf("Machine: %34s  %d\n","unknown ", header->e_machine);
    }
    
    switch(header->e_ident[EI_OSABI]) {
        case ELFOSABI_SYSV:    printf("OS/ABI:  %41s\n", "UNIX - System V"); break;
        case ELFOSABI_LINUX:   printf("OS/ABI:  %41s\n", "Linux"); break;
        default:               printf("OS/ABI:  %41s  %d ", " Unknown", header->e_ident[EI_OSABI]); break;
    }
    printf("ABI Version: %23d\n", header->e_ident[EI_ABIVERSION]);

   switch(header->e_type) {
        case ET_NONE:  printf("Type: %48s\n", "NONE (No file type)");     break;
        case ET_EXEC:  printf("Type: %54s  \n", "EXEC (Executable file)"); break;
        case ET_DYN:   printf("Type: %54s  \n", "DYN (Shared object / PIE)"); break;
        case ET_REL:   printf("Type: %54s\n", "REL (Relocatable file)");   break;
        case ET_CORE:  printf("Type: %54s\n", "CORE (Core dump)");  break;
        default:       printf("Type: %50s  %d \n", "Unknown", header->e_type); break;
    }

    printf("Entry point address:               0x%lx\n", header->e_entry);
    printf("Start of program headers:          %lu\n", header->e_phoff);
    printf("Start of section headers:          %lu\n", header->e_shoff);
    printf("Flags:                             0x%x\n", header->e_flags );
    printf("Size of this header:               %u\n", header->e_ehsize);
    printf("Size of program headers:           %u\n", header->e_phentsize);
    printf("Number of program headers:         %u\n", header->e_phnum);
    printf("Size of section headers:           %u\n", header->e_shentsize);
    printf("Number of section headers:         %u\n", header->e_shnum);
    printf("Section header string table index: %u\n", header->e_shstrndx);

    printf("\n");

   
    munmap((void *)map, info.st_size);
   close(file_descriptor);
  return 0;


}