using UnityEngine;
using System.IO.Ports;

public class SerialManager : MonoBehaviour
{
    [Header("Tracking Target")]
    public Transform targetObject;

    [Header("Serial Communication")]
    public string portName = "COM3"; //　実際のポート名で設定
    public int baudRate = 115200;

    [Header("State Control Keys")]
    public KeyCode trackKey = KeyCode.T;      // 追従モードへの切り替えキー
    public KeyCode fixKey = KeyCode.F;        // 固定モードへの切り替えキー
    public KeyCode quitKey = KeyCode.Escape;  // 終了キー

    // 状態定義
    private enum State
    {
        Active = 0, // 追従
        Fixed = 1,  // 固定
        Quit = 2    // 終了
    }
    private State currentState = State.Active;

    private SerialPort stream;
    private float targetAngle = 90;

    void Start()
    {
        stream = new SerialPort(portName, baudRate);
        stream.NewLine = "\n";
        stream.Open();
    }

    void Update()
    {
        if (Input.GetKeyDown(quitKey)) QuitApplication();
        
        if(Input.GetKeyDown(trackKey))
        {
            currentState = State.Active;
            Debug.Log("状態遷移: 【追従 (Active)】");
        }
        if(Input.GetKeyDown(fixKey))
        {
            currentState = State.Fixed;
            Debug.Log("状態遷移: 【固定 (Fixed)】");
        }

        switch (currentState)
        {
            case State.Active: // 【追従状態】

                Vector3 rot = targetObject.eulerAngles;
                targetAngle = rot.x;

                while (targetAngle > 180f) targetAngle -= 180f;
                while (targetAngle < 0f) targetAngle += 180f;

                break;

            case State.Fixed: // 【固定状態】
                break;
        }

        stream.WriteLine(((int)currentState).ToString() + "," + targetAngle.ToString("F2"));
    }


    void QuitApplication()
    {
        stream.WriteLine(((int)State.Quit).ToString() + "," + targetAngle.ToString("F2"));

#if UNITY_EDITOR
        UnityEditor.EditorApplication.isPlaying = false;
#else
        Application.Quit();
#endif
    }

    // 終了時に自動で呼ばれ、シリアルポートを安全に閉じる
    void OnDestroy()
    {
        stream.Close();
        Debug.Log("シリアルポートを閉じました。");
    }
}