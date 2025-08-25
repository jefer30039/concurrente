compile: 
	gcc -o helloWorld helloWorld.c
	gcc -o helloWorldPthreads helloWorldPthreads.c -lpthread
	gcc -o helloWorldPthreadsN helloWorldPthreadsN.c -lpthread

clean:
	rm helloWorld
	rm helloWorldPthreads
	rm helloWorldPthreadsN

rebuild: clean compile

runS:
	./helloWorld
runP:
	./helloWorldPthreads
runN:
	./helloWorldPthreadsN