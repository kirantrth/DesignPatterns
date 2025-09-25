#include <iostream>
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
      cout << "Charging using two pin adapter " << endl;
    }
    
};

class AdapterThreePin: public IThreePin 
{
  TwoPin twoPin;// This is the target(who is functionality is required) called Adaptee.
  public:
  void ChargeThreePinDevice()
  {
      cout << "AdapterThreePin trying convert from ThreePin To TwoPin adapter " << endl;
      twoPin.ChargeTwoPinDevice();
  }
  
};
void ClientCode(AdapterThreePin* charger)
{
    charger->ChargeThreePinDevice();
}
int main()
{
    cout << "ClientCode --> has only Three Pin.." << endl;
    AdapterThreePin ThreePin;
    ClientCode(&ThreePin);

    return 0;
}