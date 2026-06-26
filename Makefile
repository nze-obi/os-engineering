
a:
	rm -rf ./bin/boot.bin 
	rm -rf ./bin/kernel.bin 
	rm -rf ./bin/os.bin 
	rm -rf ./bin/kernel.asm.o
	rm -rf ./bin/kernel.o 
	rm -rf ./bin/idt.asm.o
	rm -rf ./bin/idt.o
	rm -rf ./bin/general.o
	rm -rf ./bin/general.asm.o     
	rm -rf ./bin/handlers.o 
	rm -rf ./bin/handlers.asm.o  
	rm -rf ./bin/heap.o  
	rm -rf ./bin/paging.o  
	rm -rf ./bin/paging.asm.o  
	rm -rf ./bin/disk.o   
	rm -rf ./bin/fs.o  
	rm -rf ./bin/process.o  
	rm -rf ./bin/switch.asm.o  
	rm -rf ./bin/tss.o  
	rm -rf ./bin/enter_user_mode.asm.o   
	rm -rf ./bin/user_code.o   
	rm -rf ./bin/elf.o   

 
b:
#	x86_64-elf-gcc  -ffreestanding -c kernel/kernel.c -o build/kernel.o
	i386-elf-gcc -ffreestanding -m32 -std=gnu99 -c ./src/kernel/kernel.c -o ./bin/kernel.o   

	i386-elf-gcc -ffreestanding -m32 -std=gnu99 -c ./src/idt/idt.c -o ./bin/idt.o

	i386-elf-gcc -ffreestanding -m32  -std=gnu99 -c ./src/general/general.c -o ./bin/general.o

	i386-elf-gcc -ffreestanding -m32  -std=gnu99 -c ./src/idt/handlers.c -o ./bin/handlers.o

	i386-elf-gcc -ffreestanding -m32  -std=gnu99 -c ./src/heap/heap.c -o ./bin/heap.o

	 i386-elf-gcc -ffreestanding -m32 -std=gnu99 -c ./src/paging/paging.c -o ./bin/paging.o

	i386-elf-gcc -ffreestanding -m32 -std=gnu99 -c ./src/drivers/disk.c -o ./bin/disk.o

	i386-elf-gcc -ffreestanding -m32 -std=gnu99 -c ./src/fs/fs.c -o ./bin/fs.o
	
	i386-elf-gcc -ffreestanding -m32 -std=gnu99 -c ./src/scheduler/process.c -o ./bin/process.o  

	i386-elf-gcc -ffreestanding -m32 -std=gnu99 -c ./src/tss/tss.c -o ./bin/tss.o

	i386-elf-gcc -ffreestanding -m32 -std=gnu99 -c ./src/tss/user_code.c -o ./bin/user_code.o

	i386-elf-gcc -ffreestanding -m32 -std=gnu99 -c ./src/elf/elf.c -o ./bin/elf.o

 
	nasm -f elf -g  ./src/kernel/kernel.asm -o ./bin/kernel.asm.o  
	nasm -f elf -g  ./src/idt/idt.asm -o ./bin/idt.asm.o   
	nasm -f elf -g  ./src/general/general.asm -o ./bin/general.asm.o
	nasm -f elf -g  ./src/idt/handlers.asm -o ./bin/handlers.asm.o 
	nasm -f elf -g  ./src/paging/paging.asm -o ./bin/paging.asm.o  
	nasm -f elf -g  ./src/scheduler/switch.asm -o ./bin/switch.asm.o
	nasm -f elf -g  ./src/tss/enter_user_mode.asm -o ./bin/enter_user_mode.asm.o

	i386-elf-gcc -ffreestanding -m32 -nostdlib -Ttext 0x400000 -o ./try.elf ./try.c
		
c: 

	i386-elf-ld -T ./linker.ld ./bin/kernel.asm.o ./bin/kernel.o ./bin/idt.asm.o ./bin/idt.o ./bin/general.o ./bin/general.asm.o ./bin/handlers.o ./bin/handlers.asm.o ./bin/heap.o ./bin/paging.o ./bin/paging.asm.o ./bin/disk.o ./bin/fs.o ./bin/process.o ./bin/switch.asm.o ./bin/tss.o ./bin/user_code.o ./bin/enter_user_mode.asm.o ./bin/elf.o -o ./bin/kernel.bin -ffreestanding -O0 -shared -nostdlib

#	i386-elf-ld -g -relocatable ./bin/kernel.asm.o ./bin/kernel.o ./bin/idt.asm.o ./bin/idt.o ./bin/general.o ./bin/general.asm.o ./bin/handlers.o ./bin/handlers.asm.o ./bin/heap.o -o ./build/kernelfull.o   

#	i386-elf-gcc -T ./linker.ld -o ./bin/kernel.bin -ffreestanding -O0 -nostdlib ./build/kernelfull.o  

d:
	
	nasm -f bin ./src/boot/boot.asm -o ./bin/boot.bin

e:
#	dd if=./bin/boot.bin >> ./bin/os.bin 
#	dd if=./bin/kernel.bin >> ./bin/os.bin 
#	dd if=/dev/zero bs=1048576 count=16 >> ./bin/os.bin  


	dd if=/dev/zero of=./bin/os.bin bs=512 count=2880                      
	dd if=./bin/boot.bin of=./bin/os.bin conv=notrunc
	dd if=./bin/kernel.bin of=./bin/os.bin seek=1 conv=notrunc

	dd if=./try.elf of=./bin/os.bin seek=300 conv=notrunc

#	dd if=./text.txt of=./bin/os.bin seek=201 conv=notrunc     

#	sudo mount -t vfat ./bin/os.bin /mnt/d  
#	sudo cp ./hello.txt /mnt/d  
#	sudo umount /mnt/d  
	 

#	dd if=./s.txt of=./bin/os.bin seek=50 conv=notrunc 
f: 
	qemu-system-i386 -hda ./bin/os.bin      
#	qemu-system-x86_64 -drive format=raw,file=build/os.img
 
#	-no-reboot -no-shutdown -d int     

g: 
	make a 
	make b 
	make c 
	make d 
	make e 
	make f 

y: 
	i386-elf-gcc -ffreestanding -m32 -nostdlib -Ttext 0x400000 -o ./try.elf ./try.c    
	dd if=./try.elf of=./bin/os.bin seek=218 conv=notrunc
 
z:
	dd if=/dev/zero of=./bin/os.bin bs=512 count=2880 







