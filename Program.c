using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace ConsoleApplication
{
    class Program
    {
        // Customer class to hold customer information
        class Customer
        {
            public string Name { get; set; }
            public int Bags { get; set; }
            public bool IsReseller { get; set; }
        }

        static void Main(string[] args)
        {
            List<Customer> customers = new List<Customer>();
            char choice;

            do
            {
                Customer customer = new Customer();

                // Input customer name
                Console.Write("Enter Customer Name: ");
                customer.Name = Console.ReadLine();

                // Input number of bags and validate
                Console.Write("Enter Number Of Coffee Bags (1-200): ");
                customer.Bags = GetValidBagCount();

                // Input reseller status
                Console.Write("Is Customer A Reseller? (y/Y For Yes): ");
                choice = Console.ReadLine().ToLower()[0];
                customer.IsReseller = (choice == 'y');

                // Add customer to list
                customers.Add(customer);

                // Calculate total and discount
                double totalCost = CalculateTotalCost(customer.Bags);
                double discount = CalculateDiscount(totalCost, customer.IsReseller);

                // Print the bill
                PrintBill(customer, totalCost, discount);

                // Ask to continue
                Console.Write("Input Y/y To Continue Or Any Other Key To Exit: ");
                choice = Console.ReadLine().ToLower()[0];
                Console.WriteLine();

            } while (choice == 'y');
        }

        // Validates and returns bag count between 1 and 200
        static int GetValidBagCount()
        {
            int bags;
            while (!int.TryParse(Console.ReadLine(), out bags) || bags < 1 || bags > 200)
            {
                Console.WriteLine("Value Must Be Between 1 And 200!");
                Console.Write("Re-Enter Number Of Coffee Bags (1-200): ");
            }
            return bags;
        }

        // Calculates total cost based on number of bags
        static double CalculateTotalCost(int bags)
        {
            if (bags < 6)
                return bags * 36;
            else if (bags < 16)
                return bags * 34.5;
            else
                return bags * 32.7;
        }

        // Calculates discount for resellers
        static double CalculateDiscount(double total, bool isReseller)
        {
            return isReseller ? total * 0.20 : 0.0;
        }

        // Prints the formatted bill
        static void PrintBill(Customer customer, double total, double discount)
        {
            Console.WriteLine();
            Console.WriteLine("--------------------------------------------");
            Console.WriteLine("------------------- BILL -------------------");
            Console.WriteLine("--------------------------------------------");
            Console.WriteLine("Customer Name: {0}", customer.Name);
            Console.WriteLine("Number Of Coffee Bags: {0}", customer.Bags);
            Console.WriteLine("Total Cost Of Bags: {0:C}", total);
            Console.WriteLine("Discount: {0:C}", discount);
            Console.WriteLine("--------------------------------------------");
            Console.WriteLine("Amount Payable: {0:C}", total - discount);
            Console.WriteLine("--------------------------------------------");
        }
    }
}
