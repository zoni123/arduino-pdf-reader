default:
	killall -9 socat || true
	rm -rf st7735pdf_compilable
	mkdir st7735pdf_compilable
	cp main.cpp st7735pdf_compilable/st7735pdf_compilable.ino
	arduino-cli compile --fqbn arduino:avr:uno st7735pdf_compilable/st7735pdf_compilable.ino
	arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno st7735pdf_compilable/st7735pdf_compilable.ino
	socat -v FILE:/dev/ttyACM0,b115200,raw,echo=0 udp4-listen:8080,fork,reuseaddr &   
	gcc socket.c -o socket
	rm -rf st7735pdf_compilable
run:
	./socket $(FILE)
