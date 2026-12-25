import serial
import sys
import time
import csv
from datetime import date
from pathlib import Path

PORT = "/dev/cu.usbmodem1101" #my port name
CSV_FILE = Path(__file__).parent / "sessions.csv"
COLUMNS = ["export_date", "session", "exercise", "amount", "difficulty", "pain"]

rows = [] #records for each row
got_end = False #imported all the rows

#Return biggest session number to start appending rows after it
def last_session_number():
    if not CSV_FILE.exists():
        return 0
    highest = 0
    with open(CSV_FILE, newline="") as f:
       reader = csv.DictReader(f)
       for row in reader:
           session = int(row["session"])
           if session > highest:
               highest = session
    return highest

def save_rows(rows):
    offset = last_session_number()
    today = date.today().isoformat()
    new_file = not CSV_FILE.exists()
    with open(CSV_FILE, "a", newline="") as f: #append the data
        writer = csv.writer(f)
        if new_file: #only write the header if the file did not exist
            writer.writerow(COLUMNS) 
        for session, exercise, amount, difficulty, pain in rows:
            writer.writerow([today, int(session) + offset, exercise, amount, difficulty, pain])


try:
    with serial.Serial(port=PORT, baudrate=9600, timeout=1) as arduino:
        time.sleep(2)
        print("Press Export on the arduino")
        start_time = time.time()
        while(time.time() - start_time < 60 and got_end == False): #timeout after 60s or when at the end of the output
            line = arduino.readline().decode(errors = "ignore").strip()
            if(line == "" or line.startswith("Session")): #skip empty lines or header
                continue
            if(line == "END"):
                got_end = True
                save_rows(rows)
                arduino.write(b"OK")
                arduino.flush()
                break
            values = line.split(",")
            if len(values) == 5: #make sure that the result has 5 columns
                rows.append(values)
    
    if(got_end == True):
        print(f"Received {len(rows)} entries")
    else:
        print("The export did not finish")
        sys.exit(1)

except serial.SerialException as e: #port is missing, buggy or used by another program
    print(f"Couldn't open the port {PORT} : {e}")
    print("Make sure the arduino is plugged in")
    sys.exit(1)