using System;
using System.IO;
using UnityEditor;
using UnityEditor.SceneManagement;
using UnityEngine;
using UnityEngine.Playables;
using UnityEngine.SceneManagement;
using UnityEngine.Timeline;

public static class ChapterSceneTools
{
    [MenuItem("Jett Red Door/Generate Missing Chapter Placeholders")]
    public static void Generate()
    {
        if (!EditorSceneManager.SaveCurrentModifiedScenesIfUserWantsTo())
            return;

        var setup = EditorSceneManager.GetSceneManagerSetup();
        try
        {
            for (int chapter = 1; chapter <= 20; chapter++)
            {
                string id = $"Chapter_{chapter:00}";
                string root = $"Assets/Game/Chapters/{id}";
                string levels = root + "/Levels";
                string cutscenes = root + "/Cutscenes";
                Directory.CreateDirectory(levels);
                Directory.CreateDirectory(cutscenes);
                AssetDatabase.Refresh();

                string levelPath = $"{levels}/{id}_Level.unity";
                if (!File.Exists(levelPath))
                {
                    Scene scene = EditorSceneManager.NewScene(
                        NewSceneSetup.DefaultGameObjects, NewSceneMode.Single);
                    new GameObject(id + "_Level_Environment");
                    EditorSceneManager.SaveScene(scene, levelPath);
                }

                string cutscenePath = $"{cutscenes}/{id}_Cutscene.unity";
                if (!File.Exists(cutscenePath))
                {
                    Scene scene = EditorSceneManager.NewScene(
                        NewSceneSetup.EmptyScene, NewSceneMode.Single);
                    string timelinePath = $"{cutscenes}/{id}_Timeline.playable";
                    var timeline = AssetDatabase.LoadAssetAtPath<TimelineAsset>(timelinePath);
                    if (timeline == null && !File.Exists(timelinePath))
                    {
                        timeline = ScriptableObject.CreateInstance<TimelineAsset>();
                        AssetDatabase.CreateAsset(timeline, timelinePath);
                    }
                    var director = new GameObject(id + "_Director").AddComponent<PlayableDirector>();
                    director.playableAsset = timeline;
                    director.playOnAwake = false;
                    EditorSceneManager.SaveScene(scene, cutscenePath);
                }
            }
            AssetDatabase.SaveAssets();
            AssetDatabase.Refresh();
        }
        finally
        {
            EditorSceneManager.RestoreSceneManagerSetup(setup);
        }
    }
}
