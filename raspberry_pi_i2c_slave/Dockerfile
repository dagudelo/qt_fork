# Use a slim Python image suitable for Raspberry Pi (ARM architecture)
FROM arm32v7/python:3.9-slim-buster

WORKDIR /app

# Copy the Python script into the container
COPY i2c_slave.py .

# Install any dependencies (none for this simple script, but good practice)
# RUN pip install smbus2 # If you were to use smbus2 for master operations

# Command to run the Python script when the container starts
CMD ["python3", "i2c_slave.py"]
