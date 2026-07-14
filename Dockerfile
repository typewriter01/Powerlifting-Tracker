FROM ubuntu:22.04 AS build
RUN apt-get update && apt-get install -y \
cmake g++ make git ca-certificates \
&& rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY . .
RUN cmake -B build -S . -DCMAKE_BUILD_TYPE=Release \
&& cmake --build build --config Release --target powerlifting_app
FROM ubuntu:22.04 
RUN apt-get update && apt-get install -y ca-certificates \
&& rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY --from=build /app/build/powerlifting_app ./powerlifting_app
COPY --from=build /app/frontend ./frontend
COPY --from=build /app/data ./data

EXPOSE 8080
CMD ["./powerlifting_app"]
