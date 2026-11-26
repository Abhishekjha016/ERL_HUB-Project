#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <queue>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <memory>
#include <limits>
#include <ctime>
#include <utility>

// Post-Earthquake Multi-Agency Emergency Relief Logistics Hub (ERL-HUB)
// Compile: g++ -std=c++17 -Wall -Wextra -pedantic ERL_HUB.cpp -o erl_hub

namespace ReliefOps
{

    class IncidentCommander;

    namespace Inventory
    {

        class Supply
        {
        private:
            int id{};
            std::string name;
            int quantity{};
            std::string category;

        public:
            Supply() = default;
            Supply(int supplyId, const std::string &supplyName, int amount,
                   const std::string &supplyCategory)
                : id(supplyId), name(supplyName), quantity(amount), category(supplyCategory)
            {
                if (amount < 0)
                    throw std::invalid_argument("Supply quantity cannot be negative.");
            }

            int getId() const { return id; }
            const std::string &getName() const { return name; }
            int getQuantity() const { return quantity; }
            int &quantityReference() { return quantity; }
            const std::string &getCategory() const { return category; }

            void setQuantity(int amount)
            {
                if (amount < 0)
                    throw std::invalid_argument("Supply quantity cannot be negative.");
                quantity = amount;
            }

            // Function overloading: add stock by amount or set it to a new value.
            void restock(int amount)
            {
                if (amount <= 0)
                    throw std::invalid_argument("Restock amount must be positive.");
                quantity += amount;
            }
            void restock(int amount, bool replaceStock)
            {
                if (amount < 0)
                    throw std::invalid_argument("Stock cannot be negative.");
                if (replaceStock)
                    quantity = amount;
                else
                    restock(amount);
            }

            // Operators used for stock operations and manifest display.
            Supply &operator+=(int amount)
            {
                restock(amount);
                return *this;
            }
            Supply &operator-=(int amount)
            {
                if (amount <= 0)
                    throw std::invalid_argument("Dispatch amount must be positive.");
                if (amount > quantity)
                    throw std::runtime_error("Not enough stock available.");
                quantity -= amount;
                return *this;
            }
            bool operator==(const Supply &other) const { return id == other.id; }

            friend std::ostream &operator<<(std::ostream &out, const Supply &item);
            friend std::istream &operator>>(std::istream &in, Supply &item);
            friend class ::ReliefOps::IncidentCommander;
        };

        std::ostream &operator<<(std::ostream &out, const Supply &item)
        {
            out << std::left << std::setw(8) << item.id
                << std::setw(25) << item.name
                << std::setw(15) << item.category
                << std::right << std::setw(8) << item.quantity;
            return out;
        }

        std::istream &operator>>(std::istream &in, Supply &item)
        {
            int newQuantity;
            in >> item.id >> std::ws;
            std::getline(in, item.name);
            if (!in)
                return in;
            std::getline(in, item.category);
            if (!(in >> newQuantity) || newQuantity < 0)
            {
                in.setstate(std::ios::failbit);
                return in;
            }
            item.quantity = newQuantity;
            return in;
        }

        // Call by reference updates the original supply. The second overload returns
        // a reference to the stored quantity so it can be updated directly.
        void updateStock(Supply &item, int change)
        {
            if (change >= 0)
                item.restock(change);
            else
                item -= -change;
        }

        int &stockReference(Supply &item) { return item.quantityReference(); }

        // Overloaded allocation routines: ordinary volume allocation and priority triage.
        int allocateSupply(Supply &item, int requestedAmount)
        {
            item -= requestedAmount;
            return requestedAmount;
        }

        int allocateSupply(Supply &item, int requestedAmount, int urgency)
        {
            if (urgency < 1 || urgency > 5)
                throw std::invalid_argument("Medical urgency must be between 1 and 5.");
            item -= requestedAmount;
            return requestedAmount;
        }

        inline double estimatePayloadCost(double unitCost, int quantity)
        {
            return unitCost * quantity;
        }

    } // namespace Inventory

    class IncidentCommander
    {
    public:
        void applyEmergencyOverride(Inventory::Supply &item, int newQuantity)
        {
            // Demonstrates friend-class access to private inventory data.
            if (newQuantity >= 0)
                item.quantity = newQuantity;
        }
    };

    class CargoOverweightException : public std::runtime_error
    {
    public:
        explicit CargoOverweightException(const std::string &message)
            : std::runtime_error(message) {}
    };
    class FuelDepletionException : public std::runtime_error
    {
    public:
        explicit FuelDepletionException(const std::string &message)
            : std::runtime_error(message) {}
    };
    class DamagedCorridorException : public std::runtime_error
    {
    public:
        explicit DamagedCorridorException(const std::string &message)
            : std::runtime_error(message) {}
    };

    class GPSBeacon
    {
    private:
        std::string location;

    public:
        explicit GPSBeacon(const std::string &place = "Base Camp") : location(place) {}
        void updateLocation(const std::string &place) { location = place; }
        std::string getLocation() const { return location; }
    };

    class EmergencyLifeSupportUnit
    {
    private:
        int oxygenMinutes;

    public:
        explicit EmergencyLifeSupportUnit(int minutes = 120) : oxygenMinutes(minutes) {}
        void consumeOxygen(int minutes)
        {
            if (minutes < 0 || minutes > oxygenMinutes)
                throw std::runtime_error("Life-support oxygen is insufficient.");
            oxygenMinutes -= minutes;
        }
        int getOxygenMinutes() const { return oxygenMinutes; }
    };

    class ReliefVehicle
    {
    protected:
        int vehicleId;
        std::string callSign;
        double fuel;
        double cargoWeight;
        static int totalVehicles;
        static double totalDispatchedMetricTons;

    public:
        ReliefVehicle(int id, const std::string &name, double fuelLevel, double load)
            : vehicleId(id), callSign(name), fuel(fuelLevel), cargoWeight(load)
        {
            if (fuelLevel < 0 || load < 0)
                throw std::invalid_argument("Fuel and cargo cannot be negative.");
            ++totalVehicles;
        }
        virtual ~ReliefVehicle() { --totalVehicles; }

        ReliefVehicle(const ReliefVehicle &) = delete;
        ReliefVehicle &operator=(const ReliefVehicle &) = delete;

        virtual std::string vehicleType() const = 0;
        virtual void dispatch(const std::string &destination) = 0;
        virtual double maxPayload() const = 0;

        int getId() const { return vehicleId; }
        std::string getCallSign() const { return callSign; }
        double getFuel() const { return fuel; }
        double getCargoWeight() const { return cargoWeight; }
        void loadCargo(double weight)
        {
            if (weight < 0)
                throw std::invalid_argument("Cargo weight cannot be negative.");
            if (cargoWeight + weight > maxPayload())
                throw CargoOverweightException("Cargo limit exceeded for " + callSign + ".");
            cargoWeight += weight;
        }
        ReliefVehicle &operator-=(double weight)
        {
            if (weight < 0 || weight > cargoWeight)
                throw std::runtime_error("Cannot deduct more cargo than the vehicle carries.");
            cargoWeight -= weight;
            return *this;
        }

        void refuel(double amount)
        {
            if (amount <= 0)
                throw std::invalid_argument("Refuel amount must be positive.");
            fuel += amount;
        }
        static int getTotalVehicles() { return totalVehicles; }
        static void recordDispatch(double kilograms)
        {
            if (kilograms > 0)
                totalDispatchedMetricTons += kilograms / 1000.0;
        }
        static double getTotalDispatchedMetricTons() { return totalDispatchedMetricTons; }
    };
    int ReliefVehicle::totalVehicles = 0;
    double ReliefVehicle::totalDispatchedMetricTons = 0.0;

    class GroundConvoy : virtual public ReliefVehicle
    {
    public:
        GroundConvoy(int id, const std::string &name, double fuelLevel, double load)
            : ReliefVehicle(id, name, fuelLevel, load) {}
        std::string vehicleType() const override { return "Ground Convoy"; }
        double maxPayload() const override { return 12000.0; }
        void dispatch(const std::string &destination) override
        {
            if (fuel < 5)
                throw FuelDepletionException(callSign + " has insufficient fuel.");
            if (destination.find("blocked") != std::string::npos)
                throw DamagedCorridorException("Road corridor to " + destination + " is blocked.");
            fuel -= 5;
            recordDispatch(cargoWeight);
            *this -= cargoWeight; // Cargo is removed from the manifest after departure.
            std::cout << callSign << " (ground convoy) dispatched to " << destination << ".\n";
        }
    };

    class AerialTransport : virtual public ReliefVehicle
    {
    public:
        AerialTransport(int id, const std::string &name, double fuelLevel, double load)
            : ReliefVehicle(id, name, fuelLevel, load) {}
        std::string vehicleType() const override { return "Aerial Transport"; }
        double maxPayload() const override { return 5000.0; }
        void dispatch(const std::string &destination) override
        {
            if (fuel < 8)
                throw FuelDepletionException(callSign + " has insufficient aviation fuel.");
            fuel -= 8;
            recordDispatch(cargoWeight);
            *this -= cargoWeight;
            std::cout << callSign << " (aircraft) dispatched to " << destination << ".\n";
        }
    };

    class AmphibiousCraft : public ReliefVehicle
    {
    public:
        AmphibiousCraft(int id, const std::string &name, double fuelLevel, double load)
            : ReliefVehicle(id, name, fuelLevel, load) {}
        std::string vehicleType() const override { return "Amphibious Craft"; }
        double maxPayload() const override { return 3500.0; }
        void dispatch(const std::string &destination) override
        {
            if (fuel < 6)
                throw FuelDepletionException(callSign + " has insufficient fuel.");
            fuel -= 6;
            recordDispatch(cargoWeight);
            *this -= cargoWeight;
            std::cout << callSign << " (amphibious craft) dispatched to " << destination << ".\n";
        }
    };

    // Hybrid vehicle: both parent classes virtually inherit ReliefVehicle,
    // preventing duplicate ReliefVehicle subobjects (diamond inheritance).
    class MobileMedicalUnit : public GroundConvoy, public AerialTransport
    {
    private:
        GPSBeacon gps;                        // Composition: independent GPS component.
        EmergencyLifeSupportUnit lifeSupport; // Composition: independent support unit.
    public:
        MobileMedicalUnit(int id, const std::string &name, double fuelLevel, double load)
            : ReliefVehicle(id, name, fuelLevel, load),
              GroundConvoy(id, name, fuelLevel, load),
              AerialTransport(id, name, fuelLevel, load),
              gps("Regional Medical Depot"), lifeSupport(180) {}

        std::string vehicleType() const override { return "Hybrid Mobile Medical Unit"; }
        double maxPayload() const override { return 4000.0; }
        void dispatch(const std::string &destination) override
        {
            if (fuel < 7)
                throw FuelDepletionException(callSign + " has insufficient fuel.");
            fuel -= 7;
            recordDispatch(cargoWeight);
            *this -= cargoWeight;
            gps.updateLocation(destination);
            std::cout << callSign << " (hybrid medical unit) dispatched to "
                      << gps.getLocation() << ". Life-support remaining: "
                      << lifeSupport.getOxygenMinutes() << " minutes.\n";
        }
    };

    // Owns a dynamically allocated array. Copy constructor performs a deep copy.
    class ReliefCargo
    {
    private:
        int *quantities;
        std::size_t count;

    public:
        explicit ReliefCargo(std::size_t size = 0)
            : quantities(size ? new int[size]{} : nullptr), count(size) {}

        ReliefCargo(const ReliefCargo &other)
            : quantities(other.count ? new int[other.count] : nullptr), count(other.count)
        {
            for (std::size_t i = 0; i < count; ++i)
                quantities[i] = other.quantities[i];
        }

        ReliefCargo &operator=(const ReliefCargo &other)
        {
            if (this == &other)
                return *this;
            int *newData = other.count ? new int[other.count] : nullptr;
            for (std::size_t i = 0; i < other.count; ++i)
                newData[i] = other.quantities[i];
            delete[] quantities;
            quantities = newData;
            count = other.count;
            return *this;
        }

        ~ReliefCargo() { delete[] quantities; }

        int &operator[](std::size_t index)
        {
            if (index >= count)
                throw std::out_of_range("Cargo index is out of range.");
            return quantities[index];
        }
        std::size_t size() const { return count; }
    };

    struct MedicalNeed
    {
        int missionId{};
        std::string location;
        std::string item;
        int quantity{};
        int urgency{}; // 1 = routine, 5 = life-threatening
    };

    struct MedicalUrgencyFirst
    {
        bool operator()(const MedicalNeed &left, const MedicalNeed &right) const
        {
            if (left.urgency != right.urgency)
                return left.urgency > right.urgency;
            return left.missionId < right.missionId;
        }
    };

    // Generic priority queue implemented with an STL vector and sorting algorithm.
    template <typename T, typename Compare>
    class PriorityDispatchQueue
    {
    private:
        std::vector<T> entries;
        Compare compare;

    public:
        void push(const T &value)
        {
            entries.push_back(value);
            std::stable_sort(entries.begin(), entries.end(), compare);
        }
        bool empty() const { return entries.empty(); }
        std::size_t size() const { return entries.size(); }
        T pop()
        {
            if (entries.empty())
                throw std::runtime_error("Dispatch queue is empty.");
            T first = entries.front();
            entries.erase(entries.begin());
            return first;
        }
        void display() const
        {
            if (entries.empty())
            {
                std::cout << "No pending medical missions.\n";
                return;
            }
            std::cout << "\nPriority medical missions (highest urgency first):\n";
            for (const auto &need : entries)
            {
                std::cout << "Mission #" << need.missionId << " | " << need.location
                          << " | " << need.item << " x " << need.quantity
                          << " | urgency " << need.urgency << "/5\n";
            }
        }
    };

    class DistributionDepot
    {
    private:
        std::string depotName;
        std::map<int, Inventory::Supply> stock;

    public:
        explicit DistributionDepot(const std::string &name) : depotName(name) {}
        std::string getName() const { return depotName; }

        void addSupply(const Inventory::Supply &item)
        {
            auto found = stock.find(item.getId());
            if (found == stock.end())
                stock.emplace(item.getId(), item);
            else if (item == found->second)
                found->second += item.getQuantity();
        }

        bool dispatchSupply(int id, int amount)
        {
            auto found = stock.find(id);
            if (found == stock.end())
                return false;
            found->second -= amount;
            return true;
        }

        Inventory::Supply *findSupply(int id)
        {
            auto found = stock.find(id);
            return found == stock.end() ? nullptr : &found->second;
        }

        void displayStock() const
        {
            std::cout << "\nDepot: " << depotName << "\n";
            std::cout << std::left << std::setw(8) << "ID" << std::setw(25) << "Supply"
                      << std::setw(15) << "Category" << std::right << std::setw(8) << "Qty\n";
            std::cout << std::string(56, '-') << '\n';
            for (const auto &entry : stock)
                std::cout << entry.second << '\n';
            if (stock.empty())
                std::cout << "No supplies recorded.\n";
        }

        void save(std::ostream &out) const
        {
            std::size_t length = depotName.size();
            out.write(reinterpret_cast<const char *>(&length), sizeof(length));
            out.write(depotName.data(), static_cast<std::streamsize>(length));
            std::size_t total = stock.size();
            out.write(reinterpret_cast<const char *>(&total), sizeof(total));
            for (const auto &pair : stock)
            {
                const auto &item = pair.second;
                int id = item.getId(), qty = item.getQuantity();
                std::size_t n = item.getName().size(), c = item.getCategory().size();
                out.write(reinterpret_cast<const char *>(&id), sizeof(id));
                out.write(reinterpret_cast<const char *>(&qty), sizeof(qty));
                out.write(reinterpret_cast<const char *>(&n), sizeof(n));
                out.write(item.getName().data(), static_cast<std::streamsize>(n));
                out.write(reinterpret_cast<const char *>(&c), sizeof(c));
                out.write(item.getCategory().data(), static_cast<std::streamsize>(c));
            }
        }

        bool load(std::istream &in)
        {
            std::size_t length = 0, total = 0;
            if (!in.read(reinterpret_cast<char *>(&length), sizeof(length)))
                return false;
            if (length > 1000)
                return false;
            std::string newName(length, '\0');
            if (!in.read(&newName[0], static_cast<std::streamsize>(length)))
                return false;
            if (!in.read(reinterpret_cast<char *>(&total), sizeof(total)) || total > 10000)
                return false;
            std::map<int, Inventory::Supply> loaded;
            for (std::size_t i = 0; i < total; ++i)
            {
                int id = 0, qty = 0;
                std::size_t n = 0, c = 0;
                if (!in.read(reinterpret_cast<char *>(&id), sizeof(id)) ||
                    !in.read(reinterpret_cast<char *>(&qty), sizeof(qty)) ||
                    !in.read(reinterpret_cast<char *>(&n), sizeof(n)) || n > 1000)
                    return false;
                std::string name(n, '\0');
                if (!in.read(&name[0], static_cast<std::streamsize>(n)) ||
                    !in.read(reinterpret_cast<char *>(&c), sizeof(c)) || c > 1000)
                    return false;
                std::string category(c, '\0');
                if (!in.read(&category[0], static_cast<std::streamsize>(c)))
                    return false;
                loaded.emplace(id, Inventory::Supply(id, name, qty, category));
            }
            depotName = newName;
            stock = std::move(loaded);
            return true;
        }
    };

    // Custom output manipulators for a readable dispatch manifest.
    std::ostream &manifestHeader(std::ostream &out)
    {
        out << "\n================ RELIEF DISPATCH MANIFEST ================\n";
        out << std::left << std::setw(10) << "Mission" << std::setw(22) << "Destination"
            << std::setw(20) << "Vehicle" << "Status\n";
        out << std::string(68, '-') << '\n';
        return out;
    }
    std::ostream &manifestFooter(std::ostream &out)
    {
        return out << std::string(68, '=') << '\n';
    }

    struct MissionRecord
    {
        int id{};
        std::string destination;
        std::string vehicle;
        std::string status;
    };

    class ReliefHub
    {
    private:
        DistributionDepot depot;
        std::vector<std::unique_ptr<ReliefVehicle>> fleet;
        std::vector<MissionRecord> missions;
        PriorityDispatchQueue<MedicalNeed, MedicalUrgencyFirst> medicalQueue;
        int nextMissionId{1001};
        const std::string dataFile{"erl_hub_data.bin"};
        const std::string logFile{"erl_hub_incidents.log"};

        void logIncident(const std::string &message) const
        {
            std::ofstream log(logFile, std::ios::app);
            if (log)
            {
                std::time_t now = std::time(nullptr);
                log << std::put_time(std::localtime(&now), "%Y-%m-%d %H:%M:%S")
                    << " | " << message << '\n';
            }
        }

        void addSampleData()
        {
            depot.addSupply(Inventory::Supply(1, "Drinking Water", 500, "Essential"));
            depot.addSupply(Inventory::Supply(2, "First Aid Kits", 120, "Medical"));
            depot.addSupply(Inventory::Supply(3, "Trauma Medicine", 80, "Medical"));
            depot.addSupply(Inventory::Supply(4, "Thermal Blankets", 250, "Shelter"));
            fleet.push_back(std::make_unique<GroundConvoy>(201, "GC-Alpha", 80, 1000));
            fleet.push_back(std::make_unique<AerialTransport>(202, "Air-Rescue-1", 90, 500));
            fleet.push_back(std::make_unique<AmphibiousCraft>(203, "Boat-3", 70, 300));
            fleet.push_back(std::make_unique<MobileMedicalUnit>(204, "Med-Hybrid-1", 100, 700));
        }

    public:
        ReliefHub() : depot("Central Relief Depot") { addSampleData(); }

        void showDashboard() const
        {
            std::cout << "\n========== ERL-HUB DASHBOARD ==========\n"
                      << "Depot: " << depot.getName() << '\n'
                      << "Vehicles available: " << fleet.size() << '\n'
                      << "Active vehicle objects: " << ReliefVehicle::getTotalVehicles() << '\n'
                      << "Total dispatched cargo: " << ReliefVehicle::getTotalDispatchedMetricTons() << " metric tons\n"
                      << "Recorded missions: " << missions.size() << '\n'
                      << "Pending medical missions: " << medicalQueue.size() << '\n';
        }

        void showInventory() const { depot.displayStock(); }

        void restockInventory()
        {
            int id, amount;
            std::cout << "Supply ID: ";
            std::cin >> id;
            std::cout << "Quantity to add: ";
            std::cin >> amount;
            Inventory::Supply *item = depot.findSupply(id);
            if (!item)
            {
                std::cout << "Supply ID not found.\n";
                return;
            }
            Inventory::updateStock(*item, amount);
            std::cout << "Stock updated successfully.\n";
            logIncident("Inventory restocked: " + item->getName());
        }

        void addNewSupply()
        {
            int id, amount;
            std::string name, category;
            std::cout << "New supply ID: ";
            std::cin >> id;
            std::cout << "Supply name: ";
            std::getline(std::cin >> std::ws, name);
            std::cout << "Category: ";
            std::getline(std::cin, category);
            std::cout << "Opening quantity: ";
            std::cin >> amount;
            if (amount < 0)
                throw std::invalid_argument("Quantity cannot be negative.");
            depot.addSupply(Inventory::Supply(id, name, amount, category));
            std::cout << "Supply saved in depot inventory.\n";
        }

        void showFleet() const
        {
            std::cout << "\n---------------- VEHICLE FLEET ----------------\n";
            for (const auto &vehicle : fleet)
            {
                std::cout << "ID: " << vehicle->getId() << " | " << vehicle->getCallSign()
                          << " | Type: " << vehicle->vehicleType()
                          << " | Fuel: " << vehicle->getFuel()
                          << " | Cargo: " << vehicle->getCargoWeight() << " kg\n";
            }
        }

        void dispatchVehicle()
        {
            showFleet();
            int id;
            std::string destination;
            std::cout << "Enter vehicle ID: ";
            std::cin >> id;
            std::cout << "Destination (include word 'blocked' to test road exception): ";
            std::getline(std::cin >> std::ws, destination);
            auto found = std::find_if(fleet.begin(), fleet.end(),
                                      [id](const std::unique_ptr<ReliefVehicle> &vehicle)
                                      { return vehicle->getId() == id; });
            if (found == fleet.end())
            {
                std::cout << "Vehicle not found.\n";
                return;
            }
            (*found)->dispatch(destination); // Runtime polymorphism through base pointer.
            MissionRecord record{nextMissionId++, destination, (*found)->getCallSign(), "Dispatched"};
            missions.push_back(record);
            std::cout << manifestHeader << std::left << std::setw(10) << record.id
                      << std::setw(22) << record.destination << std::setw(20) << record.vehicle
                      << record.status << manifestFooter;
            logIncident("Vehicle " + record.vehicle + " dispatched to " + destination);
        }

        void loadVehicleCargo()
        {
            int id;
            double weight;
            std::cout << "Vehicle ID: ";
            std::cin >> id;
            std::cout << "Additional cargo weight (kg): ";
            std::cin >> weight;
            auto found = std::find_if(fleet.begin(), fleet.end(),
                                      [id](const std::unique_ptr<ReliefVehicle> &vehicle)
                                      { return vehicle->getId() == id; });
            if (found == fleet.end())
            {
                std::cout << "Vehicle not found.\n";
                return;
            }
            (*found)->loadCargo(weight);
            std::cout << "Cargo loaded successfully.\n";
        }

        void addMedicalMission()
        {
            MedicalNeed need;
            need.missionId = nextMissionId++;
            std::cout << "Affected location: ";
            std::getline(std::cin >> std::ws, need.location);
            std::cout << "Required medical supply: ";
            std::getline(std::cin, need.item);
            std::cout << "Required quantity: ";
            std::cin >> need.quantity;
            std::cout << "Urgency (1 routine - 5 life-threatening): ";
            std::cin >> need.urgency;
            if (need.quantity <= 0 || need.urgency < 1 || need.urgency > 5)
                throw std::invalid_argument("Enter a positive quantity and urgency from 1 to 5.");
            medicalQueue.push(need);
            std::cout << "Medical mission added to priority queue.\n";
        }

        void showMedicalQueue() const { medicalQueue.display(); }

        void processMedicalMission()
        {
            if (medicalQueue.empty())
            {
                std::cout << "No medical mission is waiting.\n";
                return;
            }
            MedicalNeed need = medicalQueue.pop();
            std::cout << "Dispatching highest-priority medical mission:\n"
                      << "Mission #" << need.missionId << " to " << need.location
                      << " | " << need.item << " x " << need.quantity
                      << " | urgency " << need.urgency << "/5\n";
            logIncident("Medical mission " + std::to_string(need.missionId) + " processed");
        }

        void sortMedicalNeedsDemo() const
        {
            std::vector<MedicalNeed> needs{
                {1, "Sector A", "Trauma kits", 10, 3},
                {2, "Sector C", "Blood units", 6, 5},
                {3, "Sector B", "Oxygen cylinders", 8, 4}};
            std::sort(needs.begin(), needs.end(), MedicalUrgencyFirst{});
            std::cout << "\nMedical needs sorted by urgency using a custom function object:\n";
            std::for_each(needs.begin(), needs.end(), [](const MedicalNeed &need)
                          { std::cout << need.location << " - " << need.item << " - urgency " << need.urgency << "/5\n"; });
        }

        void showMissions() const
        {
            std::cout << manifestHeader;
            if (missions.empty())
                std::cout << "No dispatches recorded yet.\n";
            for (const auto &mission : missions)
                std::cout << std::left << std::setw(10) << mission.id
                          << std::setw(22) << mission.destination
                          << std::setw(20) << mission.vehicle << mission.status << '\n';
            std::cout << manifestFooter;
        }

        void saveData() const
        {
            std::ofstream out(dataFile, std::ios::binary);
            if (!out)
                throw std::runtime_error("Could not open binary data file for writing.");
            depot.save(out);
            std::size_t total = missions.size();
            out.write(reinterpret_cast<const char *>(&total), sizeof(total));
            for (const auto &mission : missions)
            {
                out.write(reinterpret_cast<const char *>(&mission.id), sizeof(mission.id));
                auto writeString = [&out](const std::string &value)
                {
                    std::size_t length = value.size();
                    out.write(reinterpret_cast<const char *>(&length), sizeof(length));
                    out.write(value.data(), static_cast<std::streamsize>(length));
                };
                writeString(mission.destination);
                writeString(mission.vehicle);
                writeString(mission.status);
            }
            if (!out)
                throw std::runtime_error("An error occurred while saving the data.");
            std::cout << "Inventory and mission records saved to " << dataFile << ".\n";
        }

        void loadData()
        {
            std::ifstream in(dataFile, std::ios::binary);
            if (!in)
            {
                std::cout << "No saved data file found. Using current session data.\n";
                return;
            }
            if (!depot.load(in))
                throw std::runtime_error("Saved depot data is damaged or invalid.");
            std::size_t total = 0;
            if (!in.read(reinterpret_cast<char *>(&total), sizeof(total)) || total > 100000)
                throw std::runtime_error("Saved mission data is invalid.");
            std::vector<MissionRecord> loaded;
            auto readString = [&in](std::string &value)
            {
                std::size_t length = 0;
                if (!in.read(reinterpret_cast<char *>(&length), sizeof(length)) || length > 10000)
                    return false;
                value.assign(length, '\0');
                return static_cast<bool>(in.read(&value[0], static_cast<std::streamsize>(length)));
            };
            for (std::size_t i = 0; i < total; ++i)
            {
                MissionRecord mission;
                if (!in.read(reinterpret_cast<char *>(&mission.id), sizeof(mission.id)) ||
                    !readString(mission.destination) || !readString(mission.vehicle) ||
                    !readString(mission.status))
                    throw std::runtime_error("Mission file is incomplete.");
                loaded.push_back(std::move(mission));
            }
            missions = std::move(loaded);
            if (!missions.empty())
                nextMissionId = missions.back().id + 1;
            std::cout << "Saved inventory and mission records restored successfully.\n";
        }

        void demonstrateOOPFeatures()
        {
            std::cout << "\n========== OOP CONCEPT DEMONSTRATION ==========\n";
            ReliefCargo original(3);
            original[0] = 10;
            original[1] = 20;
            original[2] = 30;
            ReliefCargo copied(original); // Deep-copy constructor.
            copied[0] = 999;
            std::cout << "Dynamic array original first value: " << original[0]
                      << " | copied first value: " << copied[0] << '\n';

            Inventory::Supply demo(99, "Demo Water", 25, "Essential");
            demo += 5;
            demo -= 2;
            std::cout << "Supply after operator += and -=: " << demo.getQuantity() << '\n';
            Inventory::Supply allocationDemo(100, "Triage Packs", 20, "Medical");
            Inventory::allocateSupply(allocationDemo, 4);
            Inventory::allocateSupply(allocationDemo, 3, 5);
            std::cout << "Remaining triage packs after standard and priority allocation: "
                      << allocationDemo.getQuantity() << '\n';
            std::cout << "Estimated payload cost (inline function, $2 each): $"
                      << Inventory::estimatePayloadCost(2.0, demo.getQuantity()) << '\n';

            int &quantity = Inventory::stockReference(demo);
            quantity += 1;
            std::cout << "Quantity changed through returned reference: " << demo.getQuantity() << '\n';

            IncidentCommander commander;
            commander.applyEmergencyOverride(demo, 40);
            std::cout << "Quantity after friend-class emergency override: " << demo.getQuantity() << '\n';
            sortMedicalNeedsDemo();
        }
    };

    void clearInput()
    {
        if (!std::cin)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

} // namespace ReliefOps

int main()
{
    using namespace ReliefOps;
    ReliefHub hub;

    std::cout << "\n============================================================\n"
              << " POST-EARTHQUAKE EMERGENCY RELIEF LOGISTICS HUB (ERL-HUB)\n"
              << "============================================================\n";

    try
    {
        hub.loadData();
    }
    catch (const std::exception &error)
    {
        std::cout << "Load warning: " << error.what() << '\n';
    }

    int choice = 0;
    do
    {
        std::cout << "\n-------------------- MAIN MENU --------------------\n"
                  << "1. View dashboard\n"
                  << "2. View relief inventory\n"
                  << "3. Add a new supply\n"
                  << "4. Restock existing supply\n"
                  << "5. View vehicle fleet\n"
                  << "6. Load cargo into a vehicle\n"
                  << "7. Dispatch a vehicle\n"
                  << "8. Add emergency medical mission\n"
                  << "9. View medical priority queue\n"
                  << "10. Process highest-priority medical mission\n"
                  << "11. View dispatch manifest\n"
                  << "12. Save data to binary file\n"
                  << "13. Demonstrate OOP syllabus concepts\n"
                  << "0. Save and exit\n"
                  << "Choose an option: ";

        if (!(std::cin >> choice))
        {
            clearInput();
            std::cout << "Please enter a valid menu number.\n";
            continue;
        }

        try
        {
            switch (choice)
            {
            case 1:
                hub.showDashboard();
                break;
            case 2:
                hub.showInventory();
                break;
            case 3:
                hub.addNewSupply();
                break;
            case 4:
                hub.restockInventory();
                break;
            case 5:
                hub.showFleet();
                break;
            case 6:
                hub.loadVehicleCargo();
                break;
            case 7:
                hub.dispatchVehicle();
                break;
            case 8:
                hub.addMedicalMission();
                break;
            case 9:
                hub.showMedicalQueue();
                break;
            case 10:
                hub.processMedicalMission();
                break;
            case 11:
                hub.showMissions();
                break;
            case 12:
                hub.saveData();
                break;
            case 13:
                hub.demonstrateOOPFeatures();
                break;
            case 0:
                hub.saveData();
                std::cout << "Emergency Relief Logistics Hub closed. Stay safe!\n";
                break;
            default:
                std::cout << "Invalid option. Please choose again.\n";
            }
        }
        catch (const CargoOverweightException &error)
        {
            std::cout << "Cargo error: " << error.what() << '\n';
        }
        catch (const FuelDepletionException &error)
        {
            std::cout << "Fuel error: " << error.what() << '\n';
        }
        catch (const DamagedCorridorException &error)
        {
            std::cout << "Route error: " << error.what() << '\n';
        }
        catch (const std::exception &error)
        {
            std::cout << "Operation failed: " << error.what() << '\n';
        }
    } while (choice != 0);

    return 0;
}
