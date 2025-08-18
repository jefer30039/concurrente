compile: 
	gcc -o helloWorld helloWorld.c
	gcc -o helloWorldPthreads helloWorldPthreads.c -lpthread

clean:
	rm helloWorld
	rm helloWorldPthreads

rebuild: clean compile

runS:
	./helloWorld
runP:
	./helloWorldPthreads