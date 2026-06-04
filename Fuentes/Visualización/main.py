import tkinter as tk
from tkinter import filedialog, ttk
import pandas as pd

import serial.tools.list_ports

from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
from matplotlib.figure import Figure


class PPGViewer:

    def __init__(self, root):

        self.root = root
        self.root.title("Visualizador PPG")

        self.data = None
        self.index = 0
        self.running = False

        self.recording = False
        self.record_start_time = None
        self.recorded_samples = []

        # ------------------------
        # Botones
        # ------------------------

        frame_buttons = tk.Frame(root)
        frame_buttons.pack(pady=10)

        self.btn_connect = tk.Button(
            frame_buttons,
            text="Conectar",
            command=self.connect_com
        )
        self.btn_connect.pack(side=tk.LEFT, padx=5)

        self.btn_start = tk.Button(
            frame_buttons,
            text="Iniciar",
            command=self.start_plot
        )
        self.btn_start.pack(side=tk.LEFT, padx=5)

        self.btn_stop = tk.Button(
            frame_buttons,
            text="Detener",
            command=self.stop_plot
        )
        self.btn_stop.pack(side=tk.LEFT, padx=5)

        self.modos = ttk.Combobox(frame_buttons,values=["Tiempo real","Demo"], state="readonly")
        self.modos.current(0)
        self.modos.bind("<<ComboboxSelected>>", self.cambio_modo)
        self.modos.pack(side=tk.LEFT, padx=5)

        self.puertos = ttk.Combobox(frame_buttons,values=[], state="readonly")
        self.puertos.bind("<<ComboboxSelected>>", self.cambio_puerto)
        self.puertos.pack(side=tk.LEFT, padx=5)

        self.btn_save = tk.Button(
            frame_buttons,
            text="Guardar 30s",
            command=self.save_signal
        )
        self.btn_save.pack(side=tk.LEFT, padx=5)

        # ------------------------
        # Gráfico
        # ------------------------

        self.fig = Figure(figsize=(8, 4), dpi=100)
        self.ax = self.fig.add_subplot(111)

        self.ax.set_title("PPG")
        self.ax.set_xlabel("Tiempo [s]")
        self.ax.set_ylabel("Amplitud")

        self.line_red, = self.ax.plot([], [], label="RED")
        self.line_ir, = self.ax.plot([], [], label="IR")

        self.ax.legend()

        self.canvas = FigureCanvasTkAgg(self.fig, master=root)
        self.canvas.get_tk_widget().pack(fill=tk.BOTH, expand=True)

        # buffers de visualización

        self.time_data = []
        self.red_data = []
        self.ir_data = []

        self.ser = None
        self.cambio_modo(None)

    
    def cambio_modo(self, event):
        modo = self.modos.get()

        if modo == "Tiempo real":
            self.btn_connect.config(command=self.connect_com)
            ports = serial.tools.list_ports.comports()
            port_list = [port.device for port in ports]
            self.puertos["values"] = port_list
            if port_list:
                self.puertos.current(0)
            self.puertos.pack(side=tk.LEFT,padx=5)
        else:
            self.btn_connect.config(command=self.connect_csv)
            self.puertos.pack_forget()
        print("Seleccionado:", modo)

    def cambio_puerto(self,event):
        print("Nuevo puerto",self.puertos.get())

    def connect_csv(self):

        filename = filedialog.askopenfilename(
            filetypes=[("CSV files", "*.csv")]
        )

        if not filename:
            return

        self.data = pd.read_csv(filename)

        self.index = 0

        self.time_data.clear()
        self.red_data.clear()
        self.ir_data.clear()

        print("CSV cargado")

    def connect_com(self):
        puerto = self.puertos.get()
        self.ser = serial.Serial(puerto, baudrate=115200, timeout=1)
        print("Conectado a", puerto)
        
    def start_plot(self):

        modo = self.modos.get()

        if modo == "Demo" and self.data is None:
            print("No hay CSV cargado")
            return
        
        if modo == "Tiempo real" and self.ser is None:
            print("No hay puerto conectado")
            return

        self.running = True
        self.update_plot()

    def stop_plot(self):

        self.running = False

    def update_plot(self):

        if not self.running:
            return
        
        modo = self.modos.get()

        if modo == "Demo":
            self.update_csv()

        else:
            self.update_serial()

        self.root.after(10,self.update_plot)

    def update_csv(self):

        if self.index >= len(self.data):
            self.running = False
            print("Fin del archivo")
            return

        row = self.data.iloc[self.index]

        self.time_data.append(row["timestamp"])
        self.red_data.append(row["red"])
        self.ir_data.append(row["ir"])

        self.index += 1

        self.refresh_graph()

    def update_serial(self):

        if self.ser is None:
            return
        
        while self.ser.in_waiting:

            line = self.ser.readline().decode("utf-8",errors="ignore").strip()

            try:
                timestamp, red, ir = map(int,line.split(","))

                if self.recording:
                    self.recorded_samples.append([timestamp,red,ir])

            except:
                continue

            self.time_data.append(timestamp)
            self.red_data.append(red)
            self.ir_data.append(ir)
        
        self.refresh_graph()

        if self.recording:
            elapsed = (pd.Timestamp.now() - self.record_start_time).total_seconds()
            if elapsed >= 30:
                self.finish_recording()


    def refresh_graph(self):
        
        window = 500

        x = self.time_data[-window:]
        red = self.red_data[-window:]
        ir = self.ir_data[-window:]

        self.line_red.set_data(x, red)
        self.line_ir.set_data(x, ir)

        self.ax.relim()
        self.ax.autoscale_view()

        self.canvas.draw_idle()
    
    def save_signal(self):
        if self.ser is None:
            print("No hay puerto conectado")
            return

        self.recorded_samples.clear()

        self.recording = True

        self.record_start_time = pd.Timestamp.now()

        print("Grabando 30 segundos...")

    def finish_recording(self):

        self.recording = False

        df = pd.DataFrame(
            self.recorded_samples,
            columns=["timestamp", "red", "ir"]
        )

        filename = (
            pd.Timestamp.now()
            .strftime("ppg_%Y%m%d_%H%M%S.csv")
        )

        df.to_csv(
            filename,
            index=False
        )

        print(
            f"Archivo guardado: {filename}"
        )

        print(
            f"Muestras guardadas: {len(df)}"
        )


if __name__ == "__main__":

    root = tk.Tk()
    app = PPGViewer(root)
    root.mainloop()