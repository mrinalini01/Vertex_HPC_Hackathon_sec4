import streamlit as st
import subprocess
import matplotlib.pyplot as plt

st.set_page_config(page_title="HPC Monte Carlo Dashboard", layout="wide")

st.title("🚀 HPC Monte Carlo Option Pricing Dashboard")

# ---------------- HELPER FUNCTION ----------------
def parse_output(output):
    price, time_taken, ci = None, None, None

    for line in output.split("\n"):
        if "Option Price" in line:
            price = float(line.split(":")[1])
        elif "Time Taken" in line:
            time_taken = float(line.split(":")[1].split()[0])
        elif "Confidence Interval" in line:
            ci = line.split(":")[1].strip()

    return price, time_taken, ci


# ---------------- TABS ----------------
tab1, tab2, tab3 = st.tabs(["🔧 Run Simulation", "📊 Performance Graphs", "📘 Conclusion"])

# =========================================================
# 🔧 TAB 1 — RUN SIMULATION
# =========================================================
with tab1:
    col1, col2 = st.columns([2, 1])

    with col1:
        st.subheader("Run Simulation")

        mode = st.selectbox(
            "Select Mode",
            ["Sequential", "OpenMP", "MPI (2 processes)"]
        )

        if st.button("Run Simulation"):

            if mode == "Sequential":
                cmd = "../sequential/mc"
                explanation = "Sequential execution serves as the baseline with no parallelism."

            elif mode == "OpenMP":
                cmd = "../openmp/mc_omp"
                explanation = "OpenMP uses multiple threads, reducing execution time via shared-memory parallelism."

            else:
                cmd = "mpirun -np 2 ../mpi/mc_mpi"
                explanation = "MPI distributes computation across processes, improving performance through distributed parallelism."

            try:
                output = subprocess.check_output(cmd, shell=True).decode()
                price, time_taken, ci = parse_output(output)

                st.success("Simulation Completed ✅")

                st.metric("💰 Option Price", f"{price:.4f}")
                st.metric("⏱ Time Taken (s)", f"{time_taken:.4f}")

                if ci:
                    st.info(f"📉 Confidence Interval: {ci}")

                # 🔥 Dynamic conclusion
                st.markdown("### 📌 Observation")
                st.write(explanation)

            except Exception as e:
                st.error(str(e))

    with col2:
        st.subheader("Project Info")
        st.write("• Monte Carlo Option Pricing")
        st.write("• OpenMP & MPI Parallelization")
        st.write("• HPC Performance Analysis")
        st.write("• Speedup Visualization")


# =========================================================
# 📊 TAB 2 — PERFORMANCE GRAPHS
# =========================================================
with tab2:

    st.subheader("OpenMP Speedup")

    if st.button("Generate OpenMP Graph"):
        threads = [1, 2, 4, 8]
        times = []

        for t in threads:
            cmd = f"export OMP_NUM_THREADS={t} && ../openmp/mc_omp"
            output = subprocess.check_output(cmd, shell=True).decode()

            for line in output.split("\n"):
                if "Time Taken" in line:
                    times.append(float(line.split(":")[1].split()[0]))

        base = times[0]
        speedup = [base / t for t in times]

        fig, ax = plt.subplots(figsize=(5, 3))   # 👈 REDUCED SIZE
        ax.plot(threads, speedup, marker='o')
        ax.set_title("OpenMP Speedup")
        ax.set_xlabel("Threads")
        ax.set_ylabel("Speedup")
        ax.grid()

        st.pyplot(fig)

        st.caption("Observation: Speed increases with threads, though not perfectly linear due to overhead.")

    st.subheader("MPI Speedup")

    if st.button("Generate MPI Graph"):
        processes = [1, 2]
        times = []

        for p in processes:
            cmd = f"mpirun -np {p} ../mpi/mc_mpi"
            output = subprocess.check_output(cmd, shell=True).decode()

            for line in output.split("\n"):
                if "Time Taken" in line:
                    times.append(float(line.split(":")[1].split()[0]))

        base = times[0]
        speedup = [base / t for t in times]

        fig, ax = plt.subplots(figsize=(5, 3))   # 👈 REDUCED SIZE
        ax.plot(processes, speedup, marker='o')
        ax.set_title("MPI Speedup")
        ax.set_xlabel("Processes")
        ax.set_ylabel("Speedup")
        ax.grid()

        st.pyplot(fig)

        st.caption("Observation: Increasing processes reduces execution time due to distributed computation.")

    st.subheader("Combined Comparison")

    if st.button("Generate Combined Graph"):
        labels = ["Sequential", "OpenMP", "MPI"]
        times = []

        # Sequential
        out = subprocess.check_output("../sequential/mc", shell=True).decode()
        for line in out.split("\n"):
            if "Time Taken" in line:
                times.append(float(line.split(":")[1].split()[0]))

        # OpenMP
        out = subprocess.check_output(
            "export OMP_NUM_THREADS=4 && ../openmp/mc_omp",
            shell=True
        ).decode()
        for line in out.split("\n"):
            if "Time Taken" in line:
                times.append(float(line.split(":")[1].split()[0]))

        # MPI
        out = subprocess.check_output(
            "mpirun -np 2 ../mpi/mc_mpi",
            shell=True
        ).decode()
        for line in out.split("\n"):
            if "Time Taken" in line:
                times.append(float(line.split(":")[1].split()[0]))

        fig, ax = plt.subplots(figsize=(5, 3))   # 👈 REDUCED SIZE
        ax.bar(labels, times)
        ax.set_title("Execution Time Comparison")
        ax.set_ylabel("Time (seconds)")

        st.pyplot(fig)

        st.caption("Observation: Parallel methods (OpenMP & MPI) outperform sequential execution.")


# =========================================================
# 📘 TAB 3 — CONCLUSION
# =========================================================
with tab3:

    st.subheader("Final Conclusion")

    st.write("""
    ✔ Sequential execution provides the baseline and has the highest execution time.

    ✔ OpenMP reduces runtime by utilizing multiple threads within a single system.

    ✔ MPI further improves performance by distributing computation across processes.

    ✔ As the number of threads/processes increases, execution time generally decreases.

    ✔ However, speedup is not perfectly linear due to communication and synchronization overhead.

    ✔ Overall, parallel computing significantly accelerates Monte Carlo simulations, making it suitable for large-scale financial computations.
    """)
