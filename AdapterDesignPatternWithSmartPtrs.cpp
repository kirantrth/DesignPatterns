#include <iostream>
#include <memory>
using namespace std;
class IThreePin
{
    public:
    virtual void ChargeThreePinDevice() = 0;
};
class TwoPin
{
    public:
    void ChargeTwoPinDevice()
    {
      cout << "Yupp! Charging using two pin adapter " << endl;
    }
    
};

class AdapterThreePin: public IThreePin 
{
  //This is the target(who is functionality is required) called Adaptee.
  std::unique_ptr<TwoPin> twoPin;
  
  public:
  AdapterThreePin():twoPin(std::make_unique<TwoPin>()) {cout << "Adapter constructed.." << endl;}
  ~AdapterThreePin() {cout << "Adapter destructed.." << endl;}
  void ChargeThreePinDevice()
  {
      cout << "AdapterThreePin trying convert from ThreePin To TwoPin adapter " << endl;
      twoPin->ChargeTwoPinDevice();
  }
  
};
void ClientCode(std::unique_ptr<AdapterThreePin>& charger)// See how the non-copyable unique_ptr is received here
//void ClientCode(std::unique_ptr<AdapterThreePin> charger)// This will work with std::move & not required.
{
    charger->ChargeThreePinDevice();
}
int main()
{
    std::unique_ptr<AdapterThreePin> ThreePin = make_unique<AdapterThreePin>();
    //ClientCode(std::move(ThreePin));
    ClientCode(ThreePin);

    return 0;
}