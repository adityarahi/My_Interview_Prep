#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include <map>

using namespace std;

enum class State {
    BOOKED,
    VACANT
};

class Movie {
private:
    string moviename;
public:
    Movie(string name) : moviename(name) {}
};

class Seat {
    string seatId;
public:
    Seat(string id) : seatId(id) {}
    string getSeatId() { return seatId; }
};

class Hall {
private:
    vector<shared_ptr<Seat>> Seats;
public:
    Hall(vector<shared_ptr<Seat>>& seats) : Seats(seats) {} 
};

class Show {
    weak_ptr<Movie> movie;
    weak_ptr<Hall> hall;
    string showtime;
    map<string, State> booking_map; // to check availability

public:
    Show(shared_ptr<Movie>& mov, shared_ptr<Hall>& h, string time) : movie(mov) , hall(h), showtime(time) {} 
};

class Theatre {
private:
    vector<shared_ptr<Hall>> halls;
    vector<shared_ptr<Show>> shows;
public:
    
};


class User {
    string username;
    vector<weak_ptr<Show>> prev_bookings;
public:
    User(string name) : username(name) {}
};

class Ticket {
private:
    weak_ptr<Show> show;
    weak_ptr<Seat> seat;
    weak_ptr<User> user;
};

class MovieLibrary { // currently ongoing movies
    vector<shared_ptr<Movie>> movieList;
public:

};