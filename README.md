# BRTS Smart Ticketing System

A file-based transport ticketing system for BRTS Ahmedabad.

## Features
- User registration and login with persistent storage
- Balance management and recharging
- Ticket booking with fare calculation
- Pass system (Daily/Weekly/Monthly)
- Travel history tracking
- Admin panel for user management

## Compilation
```bash
g++ main.cpp -o brts
./brts
```

## Admin Credentials
Username: admin
Password: admin123

## File Structure
- `users.txt` - List of all usernames
- `data/<username>.txt` - Individual user data files
