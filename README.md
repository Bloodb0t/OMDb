# 🎬 OMDb — Offline Movie Database Manager

**OMDb** (*Offline Movie Database Manager*) is a lightweight console-based application written in **C**, designed to help users manage information about **movies**, **TV series**, and **video games** completely offline.  
It offers a personal, local alternative to IMDb — ideal for users who prefer maintaining their own organized catalog without internet dependency.

---

## 🧠 Overview
OMDb allows users to:
- Store, search, and manage information about movies, TV shows, and games.  
- Maintain a personal watchlist.  
- Securely add or delete entries using password protection.  
- Keep all data stored locally in structured `.txt` files.

All features are implemented using **standard C** with no external dependencies.

---

## ⚙️ Features
- 🔍 **Search Functionality:** Search by title, genre, or release year.  
- ➕ **Add New Entries:** Insert new movies, TV shows, or games to the database.  
- 📋 **Watchlist Support:** Add or remove entries from your personal watchlist.  
- 🔒 **Password Protection:** Only authorized users can modify or delete records.  
- 💾 **Offline Data Persistence:** Data is stored locally and updated in real-time.  

---

## 🧩 Technologies Used
| Category | Description |
|---------|-------------|
| **Language** | C |
| **Core Concepts** | File handling, structures, pointers, string manipulation |
| **Development Environment** | Code::Blocks 20.03 |
| **Operating System** | Windows |

---

## 📂 Project Structure
```
OMDb/
│
├── src/
│   ├── omdb.c             # Main program logic
│   ├── head.h             # Header with structures, genre mapping, intro
│
├── bin/
│   └── omdb.exe           # Precompiled executable (Windows)
│
├── data/
│   ├── movies.txt
│   ├── tv_series.txt
│   ├── video_games.txt
│   ├── movies_watchlist.txt
│   ├── tv_series_watchlist.txt
│   ├── video_games_watchlist.txt
│   ├── patch.txt          # Password file
│   └── Read me.txt        # Instructions
│
└── README.md
```

---

## 🖥️ How to Run
### **Windows Users**
Open the `bin/` folder and double-click **`omdb.exe`**.

Or run from terminal:
```bash
cd bin
omdb.exe
```

### **Developers (Optional Rebuild)**
```bash
gcc src/omdb.c -o bin/omdb
```

---

## 🧱 Data Format & Rating Representation
OMDb stores **rating ranges**, not exact IMDb scores:

| Code | Meaning |
|------|---------|
| 1 | Very High (8.6–10) |
| 2 | High (7.6–8.5) |
| 3 | Medium (6.1–7.5) |
| 4 | Low (0–6.0) |

Example entry:
```
Inception|A thief who steals corporate secrets...|2010|1|11,19,/
```

---

## 🚀 Future Improvements
- Data export/import (CSV/JSON)  
- More advanced search filtering  
- GUI implementation (C++/Python)  
- Password hashing & multi-user support  
- SQLite database backend for scalability  

---

## 📄 License
This project is open-source under the **MIT License**.  
See the `LICENSE` file for details.

---

## 👤 Author
**G. M. Ashrafuzzaman**  
Department of Computer Science and Engineering  
Khulna University of Engineering & Technology (KUET), Bangladesh  
📧 **ashraf.404.407@gmail.com**
