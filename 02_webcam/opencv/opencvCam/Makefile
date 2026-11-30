CC:=g++

TARGET=opencvCam
OBJECT=$(TARGET).o 

CFLAGS = `pkg-config opencv4 --cflags --libs`
LIBS=`pkg-config opencv4 --cflags --libs`

all : $(TARGET) 

$(TARGET):$(OBJECT)
	$(CC) -o $@ $(OBJECT) $(LIBS)
%.o:%.cpp
	$(CC) -c -o $@ $< $(CFLAGS)
clean:
	rm -f *.o $(TARGET) 
