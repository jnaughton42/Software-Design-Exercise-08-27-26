import ctypes
import json
import tkinter as tk
from tkinter import messagebox
from tkinter import ttk

c_lib = ctypes.CDLL("../openapi/libpets.so")

# Use c_void_p so we retain the exact pointer address to free it cleanly
c_lib.get_pets_json_array_ui.argtypes = [ctypes.POINTER(ctypes.c_char_p), ctypes.c_int]
c_lib.get_pets_json_array_ui.restype = ctypes.c_void_p

c_lib.free_json_string.argtypes = [ctypes.c_void_p]
c_lib.free_json_string.restype = None

c_lib.shutdown_api_client.argtypes = []
c_lib.shutdown_api_client.restype = None

c_lib.add_pet_ui.argtypes = [ctypes.c_char_p, ctypes.c_char_p]
c_lib.add_pet_ui.restype = ctypes.c_bool

c_lib.delete_pet_ui.argtypes = [ctypes.c_long]
c_lib.delete_pet_ui.restype = ctypes.c_bool

c_lib.update_pet_ui.argtypes = [ctypes.c_long, ctypes.c_char_p, ctypes.c_char_p]
c_lib.update_pet_ui.restype = ctypes.c_bool

# Frees apiClient generated in C library when window closes
def on_closing():
    c_lib.shutdown_api_client()
    window.destroy()

# Extracts a pet dictionary into a (id, name, category, status) tuple for Treeview
def parse_pet_row(pet):
    pet_id = pet.get("id", 0)
    name = pet.get("name", "Unknown")
    status = pet.get("status", "NULL")

    # Check if category exists, is not None, and is a dictionary
    category_obj = pet.get("category")
    if category_obj is not None and isinstance(category_obj, dict):
        category = category_obj.get("name", "None")
    else:
        category = str(category_obj) if category_obj is not None else "None"

    return (pet_id, name, category, status)

# Connection to findPetsByStatus Server Call
def load_pets_from_c(status_list):
    for item in tree.get_children():
        tree.delete(item)

    encoded = [s.encode("utf-8") for s in status_list]
    status_arr = (ctypes.c_char_p * len(encoded))(*encoded)

    # Call C and get the raw memory pointer
    raw_ptr = c_lib.get_pets_json_array_ui(status_arr, len(encoded))
    if not raw_ptr:
        return

    try:
        # Extract bytes from the pointer and decode to a Python string
        json_bytes = ctypes.cast(raw_ptr, ctypes.c_char_p).value
        pets_list = json.loads(json_bytes.decode("utf-8"))

        # Populate the Tkinter Treeview
        for pet in pets_list:
             tree.insert("", tk.END, values=parse_pet_row(pet))

    finally:
        # 4. Always free the C string even if JSON parsing fails
        c_lib.free_json_string(raw_ptr)

# Add a new pet
def add_pet():
    name = pet_name_entry.get()
    category = pet_category_entry.get()
    status = pet_status_entry.get()

    name = name.strip()
    category = category.strip()
    status = status.strip()

    if name == "":
        messagebox.showwarning("Warning", "Enter a name first!")
        return

    if category == "":
        messagebox.showwarning("Warning", "Enter a category first!")
        return

    if status == "":
        messagebox.showwarning("Warning", "Enter a status first!")
        return

    print(status)

    successful = c_lib.add_pet_ui(
        name.encode("utf-8"),
        status.encode("utf-8")
    )

    if not successful:
        messagebox.showerror("Error", "Failed to add pet to server.")
        return

    load_pets_from_c(["available","pending","sold","NULL"])
    
    pet_name_entry.delete(0, tk.END)
    pet_category_entry.delete(0, tk.END)
    pet_status_entry.current(0)

# Update the selected pet
def update_pet():
    selected_id = tree.selection()
    if not selected_id:
        messagebox.showwarning("Warning", "Select a pet first!")
        return

    row_values = tree.item(selected_id[0])["values"]
    pet_id = int(row_values[0])

    # Fall back to existing row values if fields are left blank
    name = pet_name_entry.get().strip() or str(row_values[1])
    category = str(row_values[2])  # updatePetWithForm does not modify category
    status = pet_status_entry.get().strip() or str(row_values[3])

    # Call the C function
    success = c_lib.update_pet_ui(
        pet_id,
        name.encode("utf-8"),
        status.encode("utf-8")
    )

    if success:
        load_pets_from_c(["available","pending","sold","NULL"])
        pet_name_entry.delete(0, tk.END)
        pet_category_entry.delete(0, tk.END)
        pet_status_entry.current(0)
    else:
        messagebox.showerror("Error", f"Failed to update pet ID {pet_id} on server.")


# Delete the selected pet
def delete_pet():
    selected = tree.selection()
    if not selected:
        messagebox.showwarning("Warning", "Select a pet first!")
        return

    # Grab the displayed ID (column 0) from the selected Treeview row
    row_values = tree.item(selected[0])["values"]
    pet_id = int(row_values[0])

    # Call the C function
    success = c_lib.delete_pet_ui(pet_id)

    if success:
        load_pets_from_c(["available","pending","sold","NULL"])
    else:
        messagebox.showerror("Error", f"Failed to delete pet ID {pet_id} from server.")



# Create the main window
window = tk.Tk()
window.title("Pet Database")
window.geometry("600x600")
window.protocol("WM_DELETE_WINDOW", on_closing)

# Application heading
heading = tk.Label(window, text="Pet Database", font=("Arial", 18))
heading.pack(pady=10)

# --- FRAME 1: Uses grid() internally for clean alignment ---
entry_frame = tk.Frame(window, padx=10, pady=10)
entry_frame.pack()  # Centered inside 'window' using pack()

# Row 0: Name
tk.Label(entry_frame, text="Name:").grid(row=0, column=0, sticky="w", padx=5, pady=5)
pet_name_entry = ttk.Entry(entry_frame)
pet_name_entry.grid(row=0, column=1, columnspan=2, sticky="ew", pady=5)

# Row 1: Category
tk.Label(entry_frame, text="Category:").grid(row=1, column=0, sticky="w", padx=5, pady=5)
pet_category_entry = ttk.Entry(entry_frame)
pet_category_entry.grid(row=1, column=1, columnspan=2, sticky="ew", pady=5)

# Row 2: Status
tk.Label(entry_frame, text="Status:").grid(row=2, column=0, sticky="w", padx=5, pady=5)
pet_status_entry = ttk.Combobox(entry_frame, values=["available", "pending", "sold", "NULL"], state="readonly")
pet_status_entry.grid(row=2, column=1, columnspan=2, sticky="ew", pady=5)
pet_status_entry.current(0)  # Sets default selection to "Available"

# Row 3: Buttons side-by-side
add_button = tk.Button(entry_frame, text="Add Pet", command=add_pet)
add_button.grid(row=3, column=0, padx=(0, 5), pady=10)

update_button = tk.Button(entry_frame, text="Update Selected Pet", command=update_pet)
update_button.grid(row=3, column=1, padx=(0, 0), pady=10)

delete_button = tk.Button(entry_frame, text="Delete Selected Pet", command=delete_pet)
delete_button.grid(row=3, column=2, padx=(5, 0), pady=10)


# --- FRAME 2: Uses Treeview() internally ---

# Create a dedicated frame for the table + scrollbar
table_frame = ttk.Frame(window, padding=10)
table_frame.pack(fill="both", expand=True)

# Configure the frame's grid so the Treeview expands, not the scrollbar
table_frame.rowconfigure(0, weight=1)
table_frame.columnconfigure(0, weight=1)

# Define columns and initialize Treeview
columns = ("id", "name", "category", "status")
tree = ttk.Treeview(table_frame, columns=columns, show="headings", height=5, selectmode="browse")

# Configure column headers and widths
tree.heading("id", text="ID")
tree.heading("name", text="Name")
tree.heading("category", text="Category")
tree.heading("status", text="Status")

tree.column("id", width=50, anchor="center")
tree.column("name", width=100)
tree.column("category", width=100)
tree.column("status", width=100)

# Insert rows of data
rows = [
    (1, "Barko", "Dog", "Available"),
    (2, "Gato", "Cat", "Pending"),
    (3, "Charlie", "Dog", "Sold"),
]

for row in rows:
    tree.insert("", tk.END, values=row)

tree.pack(padx=10, pady=10, fill="both", expand=True)

load_pets_from_c(["available","pending","sold","NULL"])

# Start the application
window.mainloop()
