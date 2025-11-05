## NOTE:
This project lived inside WSL and as part of my effort to bring things to GitHub, I am importing in large single commits. There may be random/useless files here, please excuse them until I have time to clean up this repo.

# Primitinder

Primitinder/New York Date is a small, console-based dating app simulator. It models profiles, preferences, swipes, matches, unmatching, and blocking. Data is read from a plain-text users file and results are written to an output file. Distance filtering uses the Haversine formula. It also uses linked lists for the container.

## Overview

The app loads users from `users.txt` into a homemade linked list (no `std::list`, no custom List/iterator classes). Each node stores a single user and basic profile fields: name, age, gender, phone, profession, school, coordinates, premium status, and preference settings (age range, max distance in miles, interested gender). Likes are provided as an underscore-separated list of phone numbers.

Supported actions:

* Show profiles that match a user’s preference (age, gender, distance)
* Show mutual matches
* Show who liked you (premium only)
* Unmatch another user
* Block another user (removes visibility both ways in profile views)

## Commands

All commands follow the same pattern:

```bash
nydate.exe users.txt output.txt <phoneNumber> <command> [<phoneNumberOther>]
```

### Show Profiles

List all profiles that satisfy the requesting user’s age, gender, and distance filters.

```bash
nydate.exe users.txt output.txt 704-736-7388 profile
```

Notes:

* Print name, age, profession, and school.
* If profession is `Undisclosed`, skip it (don’t print the word “Undisclosed”).
* If school is `Undisclosed`, skip it.
* If no profiles match:

  ```
  There are no users matching with your preference at this moment.
  ```

### Show Matches

List all users who mutually liked the requester (both swiped right on each other).

```bash
nydate.exe users.txt output.txt 722-686-8362 match
```

* Sort matches by phone number ascending (as strings).
* If there are no matches:

  ```
  You do not have any matches at this moment.
  ```

### Show Who Liked You (Premium)

List all users who liked the requester.

```bash
nydate.exe users.txt output.txt 704-736-7388 like
```

* Only available to premium users.
* If not premium:

  ```
  Only premium users can view who liked you.
  ```
* If premium but no likes:

  ```
  You have not received any likes so far.
  ```

### Unmatch Someone

Remove a mutual match between two users. Output both users’ updated match lists.

```bash
nydate.exe users.txt output.txt 405-855-9725 unmatch 595-383-2432
```

* First print the requester’s matches (after unmatching).
* Then print the other user’s matches (after unmatching).
* Handle edge cases where one or both users had only this single match (formats follow the provided examples).

### Block Someone

Block another user. Each side should no longer see the other in profile views.

```bash
nydate.exe users.txt output.txt 642-798-6219 block 405-855-9725
```

* First print all profiles shown to the requester (matching their preference), excluding the blocked user.
* Then print all profiles shown to the other user (matching their preference), excluding the requester.

## Input Format

Each line of `users.txt` has 14 space-separated fields:

```
Name Age Gender Phone Profession School Lat Lon IsPremium MinAge MaxAge MaxMiles InterestedGender Likes
```

* `IsPremium` is `true` or `false`.
* `MaxMiles` is an integer.
* `InterestedGender` is `Male`, `Female`, or `Both`.
* `Likes` is `null` or one or more phone numbers joined by underscores:

  ```
  663-979-6253_953-451-3708_410-750-5502
  ```

Keep the original order when printing profiles and likes. Sort matches by phone number ascending.

## Distance Calculation

Distances between users are computed with the Haversine formula (miles). Use one decimal place, trimmed (e.g., `11.4571` → `11.4`).

```cpp
double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    const double radiusOfEarth = 6371.0;
    lat1 *= M_PI / 180.0; lon1 *= M_PI / 180.0;
    lat2 *= M_PI / 180.0; lon2 *= M_PI / 180.0;
    double dLat = lat2 - lat1, dLon = lon2 - lon1;
    double a = sin(dLat/2)*sin(dLat/2) + cos(lat1)*cos(lat2)*sin(dLon/2)*sin(dLon/2);
    double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));
    double miles = (radiusOfEarth * c) * 0.621371;
    return miles;
}
```

## Implementation Notes

* Users are stored in a linked list of nodes (singly or doubly linked is fine).
* No `std::list`, no custom List or iterator classes.
* Parsing likes: split the underscore-delimited string; handle `null`.
* Don’t hardcode filenames—read them from `argv`.
* Keep source modular; avoid huge functions; no dumping everything into `main`.

## Examples

Show profiles:

```bash
nydate.exe users.txt output.txt 704-736-7388 profile
```

Show matches:

```bash
nydate.exe users.txt output.txt 722-686-8362 match
```

Show who liked you (premium):

```bash
nydate.exe users.txt output.txt 704-736-7388 like
```

Unmatch:

```bash
nydate.exe users.txt output.txt 405-855-9725 unmatch 595-383-2432
```

Block:

```bash
nydate.exe users.txt output.txt 642-798-6219 block 405-855-9725
```

If you want a “Build and Run” section with exact compilation commands, say so and I’ll add it.
