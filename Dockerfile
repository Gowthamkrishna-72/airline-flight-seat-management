# Multi-stage build for Airline Flight & Seat Management System
FROM gcc:13-bookworm AS builder

WORKDIR /app
COPY src/ ./src/
COPY tests/ ./tests/
COPY data/ ./data/
COPY build.sh ./

RUN chmod +x build.sh && ./build.sh

FROM debian:bookworm-slim

WORKDIR /app
COPY --from=builder /app/build/airline_system /app/airline_system
COPY --from=builder /app/data /app/data

ENV IOP_DATA_DIR=/app/data
CMD ["./airline_system"]
