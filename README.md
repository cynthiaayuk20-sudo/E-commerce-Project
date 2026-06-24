My E-commerce project.
1. Executive Overview
The objective of this final project is to engineer a robust, console-based Online Shopping System utilizing modern C++. The core focus is to model standard e-commerce workflows—including product catalog browsing, cart modification, and order checkout processing—while natively incorporating multithreading. This simulates real-world concurrency where multiple autonomous user sessions simultaneously query and modify shared inventory pools, requiring strict thread synchronization to guarantee system data integrity.
2. Core Class Architecture & Encapsulation
To enforce high cohesion and clean object-oriented design patterns, the system is segmented into three primary structural classes. All internal fields and attributes must use strict encapsulation guidelines (private or protected access specifiers exposed exclusively via public APIs):
Product Class
•	• Purpose: Responsible for modeling standalone catalog inventory items.
•	• Encapsulated State: Item name, item description, unit price, and real-time available stock quantity.
•	• Core Public APIs: Dynamic catalog manipulation routines including adding new products, removing items, and modifying existing details.
Shopping Cart Class
•	• Purpose: Manages individual user product allocations prior to completing a purchase.
•	• Encapsulated State: An internal mapping tracker linking product instances to explicit quantity selections.
•	• Core Public APIs: Inserting products into the cart, removing items, dynamically updating quantities, and calculating aggregated gross financial values.
User Class & Polymorphic Hierarchy
•	• Purpose: Captures consumer profile details and encapsulates tier-specific platform privileges.
•	• Encapsulated State: Customer name, contact email address, physical shipping destination, and an owned ShoppingCart instance.
•	• Inheritance Layout: Leverages inheritance to establish a clear hierarchy branching from an abstract base class into distinct concrete consumer tiers: Regular User, Premium User, and VIP User.
•	• Specialized Privileges: Overridden virtual functions map tier-specific benefits natively (e.g., distinct automated discount reductions applied to gross checkout totals).
3. Concurrent Operations & Transaction Safety
A central constraint of the project is simulating true real-world e-commerce multi-user traffic safely via asynchronous processing:
•	• Multithreaded Simulation: Multiple threads must be launched to concurrently emulate distinct clients adding items to carts and checking out simultaneously.
•	• Thread Synchronization Safety: To prevent critical concurrency anomalies like data races, double-spend vulnerabilities, or overselling limited stock, standard sync locks (`std::mutex` or `std::lock_guard`) must wrap critical code blocks accessing shared inventory numbers.
•	• Inventory Commit: Upon a successful transaction validation, the system automatically updates the central catalog's stock counts and prints clean, comprehensive order invoices out to the console terminal interface safely.
