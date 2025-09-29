FROM gcc:12.2.0

RUN apt-get update && apt-get install -y \
    doxygen \
    graphviz \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY src/ ./src/

RUN g++ -std=c++17 -o matrix_app src/matrix.cpp src/main.cpp
RUN g++ -std=c++17 -o test_app src/matrix.cpp src/test.cpp

CMD ["./test_app"]