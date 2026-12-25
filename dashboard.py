import streamlit as st
import subprocess
import sys
import pandas
from pathlib import Path

#streamlit run dashboard.py 

# Paths of the files
EXTRACTION_SCRIPT = Path(__file__).parent / "extract.py"
CSV_FILE = Path(__file__).parent / "sessions.csv"

# run the extract.py script to get all the data in the .csv
def import_data():
    result = subprocess.run(
        [sys.executable, str(EXTRACTION_SCRIPT)],
        capture_output=True,
        text=True,
        timeout=90
    )
    output = result.stdout.strip()
    #if extract.py had no error, it returns 0
    if(result.returncode == 0):
        if(output):
            lines = output.splitlines()
            last_line = lines[-1]
            st.success(last_line)
        else:
            st.info("Import Finished")
    else:
        st.error(f"Import failed : {output}")



st.title("Dashboard")



# Manual button import
if st.button("Import from Arduino"):
    with st.spinner("Press Export on the Arduino..."):
        import_data()

# Automatic data import if no csv file exists
if not CSV_FILE.exists():
    st.info("The file does not exists, trying to call the extract script")
    with st.spinner("Press Export on the Arduino..."):
        import_data()

# If the import failed and there is still no file, stop the program
if not CSV_FILE.exists():
    st.stop()

# Load Data
data = pandas.read_csv(CSV_FILE)

#if empty, error therefore do not display any data
if(data.empty == True):
    st.info("The csv does not contain any workout data")
    st.stop()


# ----Averages----
#Mean pain/difficulty per session
per_session = data.groupby("session")[["pain", "difficulty"]].mean()
# Mean pain/difficulty per exercise
per_exercise = data.groupby("exercise")[["pain", "difficulty"]].mean()

# ---Charts---
st.subheader("Pain and difficulty per workout")
st.line_chart(per_session)

st.subheader("Average per exercise")
st.bar_chart(per_exercise)

st.subheader("All data")
st.dataframe(data)