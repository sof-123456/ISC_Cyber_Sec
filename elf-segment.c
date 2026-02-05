#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <elf.h>


char*   get_segment_type(uint32_t  type)
{
     switch (type )
     {
        case PT_LOAD:    return "LOAD";
        case PT_DYNAMIC: return "DYNAMIC";
        case PT_INTERP:  return "INTERP";
        case PT_NOTE:    return "NOTE";
        case PT_PHDR:    return "PHDR";
        case PT_TLS:     return "TLS";
        case PT_GNU_PROPERTY:  return "GNU_PROPERTY";
        case PT_GNU_EH_FRAME: return  "GNU_EH_FRAME"; 
        case PT_GNU_STACK: return  "GNU_STACK"; 
        case PT_GNU_RELRO: return  "GNU_RELRO";

        default:         return "UNKNOWN";
     }

}


char * get_section_flags(uint32_t flags )
{

     int pos =0;
     static char buf[4];

       if (flags & PF_R  )    buf[pos++]= 'R';
       if (flags & PF_W  )    buf[pos++]= 'W';
       if (flags & PF_X)      buf[pos++] = 'X';

   buf[pos] ='\0';
     return   buf;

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


   // typedef struct {
   //         Elf64_Word   p_type;    // segment type
   //         Elf64_Word   p_flags;   // R W X
   //         Elf64_Off    p_offset;  // offset in file
   //         Elf64_Addr   p_vaddr;   // virtual address
   //         Elf64_Addr   p_paddr;   // physical address (ignored on Linux)
   //         Elf64_Xword  p_filesz;  // bytes in file
   //         Elf64_Xword  p_memsz;   // bytes in memory
   //         Elf64_Xword  p_align;   // alignment
   // } Elf64_Phdr;


  Elf64_Phdr* phdrs = (Elf64_Phdr*) (map+header->e_phoff);
  printf("\nProgram Headers (Segments):\n");
  printf("%-5s %-15s %-6s %-10s %-18s %-10s %-10s %-8s\n",
       "Num", "Type", "Flag", "Offset", "VirtAddr", "FileSz", "MemSz", "Align");

  for  (int i=0 ; i <  header->e_phnum ; i ++)  {
      
      printf("[%02d] %-15s   %-5s 0x%08lx 0x%016lx 0x%08lx 0x%08lx 0x%lx \n",
        i,
        get_segment_type(phdrs[i].p_type),
        get_section_flags(phdrs[i].p_flags),
        phdrs[i].p_offset,
        phdrs[i].p_vaddr,
        phdrs[i].p_paddr,
        phdrs[i].p_filesz,
        phdrs[i].p_memsz,
        phdrs[i].p_align
     
    );

  }   

  
////////////////////////   Section to Segment mapping ////////////////////


printf("\nSection to Segment mapping:\n");

Elf64_Shdr *shdrs = (Elf64_Shdr *)(map + header->e_shoff); 
Elf64_Shdr *shstr_shdr = shdrs + header->e_shstrndx; 
char *shstrtab = (char *)(map + shstr_shdr->sh_offset);  


printf("\n%-6s %-20s Sections\n", "Seg#", "Segment_type");

for (int   segment =0 ; segment < header->e_phnum ; segment ++)
{
     
     char *sec[header->e_shnum] ;
     int k=0;

     for (int section =0 ; section < header->e_shnum ;  section ++  )
      {

        
            //segment start <= section start
            //section end <= segment end

            if (phdrs[segment].p_offset <= shdrs[section].sh_offset  && 
                (shdrs[section].sh_offset  + shdrs[section].sh_size )   <=  (phdrs[segment].p_offset + phdrs[segment].p_filesz  )  )
               
               {
                    sec[k++]= shstrtab + shdrs[section].sh_name;
                    
               }

      }
      printf("\n[%02d]  %-20s ", segment ,  get_segment_type(phdrs[segment].p_type));
      for (int i = 0; i < k; i++) {
                     printf("  %s", sec[i]);
        }
   
}
    munmap((void *)map, info.st_size);
    close(file_descriptor);

    printf("\n");

    return 0;
}
