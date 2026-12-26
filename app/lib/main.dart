// import 'package:flutter/material.dart';
// import 'package:flutter_bluetooth_serial/flutter_bluetooth_serial.dart';
// import 'connection.dart';
// import 'led.dart';

// void main() {
//   runApp(MyApp());
// }

// class MyApp extends StatelessWidget {
//   // This widget is the root of your application.
//   @override
//   Widget build(BuildContext context) {
//     return MaterialApp(
//       title: 'Flutter Demo',
//       theme: ThemeData(
//         primarySwatch: Colors.blue,
//         visualDensity: VisualDensity.adaptivePlatformDensity,
//       ),
//       home: FutureBuilder(
//         future: FlutterBluetoothSerial.instance.requestEnable(),
//         builder: (context, future) {
//           if (future.connectionState == ConnectionState.waiting) {
//             return Scaffold(
//               body: Container(
//                 height: double.infinity,
//                 child: Center(
//                   child: Icon(
//                     Icons.bluetooth_disabled,
//                     size: 200.0,
//                     color: Colors.blue,
//                   ),
//                 ),
//               ),
//             );
//           } else {
//             return Home();
//           }
//         },
//         // child: MyHomePage(title: 'Flutter Demo Home Page'),
//       ),
//     );
//   }
// }

// class Home extends StatelessWidget {
//   @override
//   Widget build(BuildContext context) {
//     return SafeArea(
//         child: Scaffold(
//       appBar: AppBar(
//         title: Text('Connection'),
//       ),
//       body: SelectBondedDevicePage(
//         onCahtPage: (device1) {
//           BluetoothDevice device = device1;
//           Navigator.push(
//             context,
//             MaterialPageRoute(
//               builder: (context) {
//                 return ChatPage(server: device);
//               },
//             ),
//           );
//         },
//       ),
//     ));
//   }
// }

import 'dart:math';

import 'package:flutter/material.dart';
import 'package:google_fonts/google_fonts.dart';
import 'package:flutter_blue/flutter_blue.dart';

void main() {
  runApp(MyApp());
}

class MyApp extends StatelessWidget {
  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      title: 'Smart Fan',
      theme: ThemeData(primarySwatch: Colors.blue),
      home: MyHomePage(title: 'Smart Fan'),
    );
  }
}

class MyHomePage extends StatefulWidget {
  // final FlutterBlue flutterBlue = FlutterBlue.instance;
  // final List<BluetoothDevice> devicesList = [];
  MyHomePage({Key key, this.title}) : super(key: key);
  final String title;
  @override
  _MyHomePageState createState() => _MyHomePageState();
}

class _MyHomePageState extends State<MyHomePage> {
  var temperatures = [];
  var colors = [];
  bool started = false;

  // void _addDeviceTolist(final BluetoothDevice device) {
  //   if (!widget.devicesList.contains(device)) {
  //     setState(() {
  //       widget.devicesList.add(device);
  //     });
  //   }
  // }

  // @override
  // void initble() {
  //   // void initState() {
  //   //   super.initState();
  //   widget.flutterBlue.connectedDevices
  //       .asStream()
  //       .listen((List<BluetoothDevice> devices) {
  //     for (BluetoothDevice device in devices) {
  //       _addDeviceTolist(device);
  //     }
  //   });
  //   widget.flutterBlue.scanResults.listen((List<ScanResult> results) {
  //     for (ScanResult result in results) {
  //       _addDeviceTolist(result.device);
  //     }
  //   });
  //   widget.flutterBlue.startScan();
  // }

  void reload() {
    // initble();
  }

  void update() {}

  void calcColor() {
    for (int i = 0; i < 41; i++) {
      colors.add(Color.fromRGBO(((200 / 40) * i).toInt(),
          50 - ((48 / 40) * i).toInt(), 156 - ((152 / 40) * i).toInt(), 1));
    }
  }

  void init() {
    if (started != false) return;
    started = true;
    // initble();
    // print(widget.devicesList);
    for (int i = 0; i < 24; i++) temperatures.add(9.toDouble());
    calcColor();
  }

  Widget sliderSet(int val) {
    return Column(
      children: [
        Row(
          mainAxisAlignment: MainAxisAlignment.center,
          children: [
            Text(
              val.toString(),
              style: GoogleFonts.josefinSans(fontSize: 30, color: Colors.black),
            )
          ],
        ),
        Slider(
          activeColor: (temperatures[val].round() < 10.round())
              ? Colors.black
              : colors[temperatures[val].toInt() - 10],
          value: temperatures[val],
          min: 9,
          max: 50,
          divisions: 40,
          label: (temperatures[val].round() > 9.round())
              ? temperatures[val].round().toString()
              : "OFF",
          onChanged: (double value) {
            setState(() {
              temperatures[val] = value;
            });
          },
        ),
      ],
    );
  }

  @override
  Widget build(BuildContext context) {
    // print(widget.devicesList.length);
    // for (BluetoothDevice device in widget.devicesList) {
    //   print(device.name.toString() + " " + device.id.toString());
    // }
    init();
    return Scaffold(
        appBar: AppBar(
          title: Text(widget.title),
        ),
        body: Center(
          child: Container(
            width: min(MediaQuery.of(context).size.width, 700),
            child: SizedBox(
              width: min(MediaQuery.of(context).size.width, 700),
              // mainAxisAlignment: MainAxisAlignment.center,
              child: ListView(
                physics: const AlwaysScrollableScrollPhysics(),
                children: <Widget>[
                  SizedBox(
                    height: 40,
                  ),
                  for (int i = 0; i < 24; i++) sliderSet(i),
                  // _buildListViewOfDevices(),
                ],
              ),
            ),
          ),
        ),
        floatingActionButton: Row(
          mainAxisAlignment: MainAxisAlignment.end,
          children: [
            FloatingActionButton(
              onPressed: reload,
              tooltip: 'Reload Data',
              child: Icon(Icons.refresh),
            ),
            SizedBox(width: 10),
            FloatingActionButton(
              onPressed: update,
              tooltip: 'Send Data',
              child: Icon(Icons.done),
            ),
          ],
        ));
  }
}
