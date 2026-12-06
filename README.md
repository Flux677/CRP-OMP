# 🌆 Century Roleplay — open.mp Gamemode

Repositori pengembangan *gamemode* **Century Roleplay** menggunakan bahasa pemrograman **Pawn** untuk server **open.mp (Open Multiplayer)**.

Proyek ini dibuat sebagai sarana belajar bahasa Pawn secara langsung (*learning by doing*) sambil membangun sistem dasar *Roleplay* dari nol.

---

## 🎯 Tujuan Proyek
* Memahami sintaks dasar dan konsep *event-driven programming* pada bahasa **Pawn**
* Menerapkan struktur kode yang rapi dan modular menggunakan file `.inc`
* Membangun *gamemode* Roleplay yang ringan, stabil, dan bebas *warning* saat kompilasi

---

## 🛠️ Tech Stack
* **Server Engine:** [open.mp](https://open.mp/)
* **Language:** Pawn
* **Compiler:** `pawncc`
* **Dokumentasi:** [open.mp Docs](https://open.mp/docs)

---

## 📁 Struktur Folder
```text
├── gamemodes/
│   └── CRP.pwn       # File utama gamemode
├── modules/                 # Modul fitur terpisah (.inc)
├── scriptfiles/             # Penyimpanan data / database lokal
├── config.json              # Konfigurasi server open.mp
└── README.md
